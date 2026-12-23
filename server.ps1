# Lokalni server simulatoru pro Windows (bez Pythonu). Spousti se pres start.bat
# Servíruje index.html + wasm/ a prekladá C projekty (potrebuje LLVM: winget install LLVM.LLVM)
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$port = 8000
$mime = @{ '.html'='text/html; charset=utf-8'; '.js'='text/javascript'; '.css'='text/css'; '.wasm'='application/wasm'; '.md'='text/plain; charset=utf-8'; '.json'='application/json' }
$utf8 = New-Object System.Text.UTF8Encoding $false

function Find-Clang {
  $c = Get-Command clang -ErrorAction SilentlyContinue
  if ($c) { return $c.Source }
  foreach ($p in @("$env:ProgramFiles\LLVM\bin\clang.exe", "${env:ProgramFiles(x86)}\LLVM\bin\clang.exe", "$env:LOCALAPPDATA\Programs\LLVM\bin\clang.exe")) {
    if (Test-Path $p) { return $p }
  }
  return $null
}
function Run-Native($exe, $arglist) {
  $psi = New-Object System.Diagnostics.ProcessStartInfo
  $psi.FileName = $exe
  $psi.Arguments = (($arglist | ForEach-Object { if ($_ -match '[\s"]') { '"' + ($_ -replace '"','\"') + '"' } else { $_ } }) -join ' ')
  $psi.RedirectStandardOutput = $true; $psi.RedirectStandardError = $true
  $psi.UseShellExecute = $false; $psi.CreateNoWindow = $true
  $p = [System.Diagnostics.Process]::Start($psi)
  $so = $p.StandardOutput.ReadToEndAsync()
  $se = $p.StandardError.ReadToEnd()
  $p.WaitForExit()
  return @{ code = $p.ExitCode; out = ($so.Result + $se) }
}
function Get-Status {
  $c = Find-Clang
  if (-not $c) { return @{ ok = $false; why = 'Nenašel jsem překladač clang.'; hint = 'Zavři okno start.bat a spusť ho znovu, nabídne ti instalaci překladače LLVM (zdarma). Ručně: winget install LLVM.LLVM' } }
  $dir = Split-Path -Parent $c
  if (-not ((Test-Path (Join-Path $dir 'wasm-ld.exe')) -or (Get-Command wasm-ld -ErrorAction SilentlyContinue))) { return @{ ok = $false; why = 'Clang je nainstalovaný, ale chybí wasm-ld.'; hint = 'Přeinstaluj LLVM z https://github.com/llvm/llvm-project/releases (balík LLVM-...-win64.exe).' } }
  $v = (Run-Native $c @('--version')).out -split "`n" | Select-Object -First 1
  return @{ ok = $true; compiler = $v.Trim() }
}
function Compile-Project($body) {
  $clang = Find-Clang
  $req = $body | ConvertFrom-Json
  $tmp = Join-Path ([System.IO.Path]::GetTempPath()) ('mis-sim-' + [guid]::NewGuid().ToString('N').Substring(0, 8))
  New-Item -ItemType Directory -Path $tmp | Out-Null
  try {
    $srcs = @(); $incs = @{}
    foreach ($f in $req.files) {
      $rel = ([string]$f.path) -replace '\\', '/'
      if (-not $rel -or $rel.StartsWith('/') -or $rel -match '^[A-Za-z]:' -or ($rel.Split('/') -contains '..')) { continue }
      $dst = Join-Path $tmp ($rel -replace '/', '\')
      $dir = Split-Path -Parent $dst
      if (-not (Test-Path $dir)) { New-Item -ItemType Directory -Path $dir -Force | Out-Null }
      $text = [string]$f.text
      [System.IO.File]::WriteAllText($dst, $text, $utf8)
      $incs[$dir] = 1
      $name = Split-Path -Leaf $rel
      if ($rel -like '*.c' -and $name -ne 'platformMainMK.c' -and $name -ne '3uloha_cviceni.c' -and $text -notmatch '\bint\s+main\s*\(') { $srcs += $dst }
    }
    if ($srcs.Count -eq 0) { return @{ ok = $false; log = 'V projektu není žádný soubor .c, který by šel přeložit.' } }
    $out = Join-Path $tmp 'out.wasm'
    $cargs = @('--target=wasm32', '-O2', '-ffreestanding', '-fno-builtin', '-nostdlib', '-w', ('-I' + (Join-Path $root 'rt\include')))
    foreach ($d in $incs.Keys) { $cargs += ('-I' + $d) }
    $cargs += @('-Wl,--no-entry', '-Wl,--export-all', '-Wl,--allow-undefined', '-Wl,-z,stack-size=65536', '-Wl,--initial-memory=1048576', '-o', $out)
    foreach ($rc in (Get-ChildItem -Path (Join-Path $root 'rt') -Filter '*.c' | Sort-Object Name)) { $cargs += $rc.FullName }
    $cargs += $srcs
    $r = Run-Native $clang $cargs
    $log = $r.out.Replace($tmp + '\', '').Replace($tmp, '')
    if ($r.code -ne 0 -or -not (Test-Path $out)) { if (-not $log) { $log = 'Překlad selhal.' }; return @{ ok = $false; log = $log } }
    if (-not $log) { $log = 'Překlad proběhl bez chyb (' + $srcs.Count + ' souborů .c).' }
    return @{ ok = $true; log = $log; wasm = [Convert]::ToBase64String([System.IO.File]::ReadAllBytes($out)) }
  } finally { Remove-Item -Recurse -Force $tmp -ErrorAction SilentlyContinue }
}
function Send-Json($ctx, $obj) {
  $b = $utf8.GetBytes(($obj | ConvertTo-Json -Compress -Depth 4))
  $ctx.Response.ContentType = 'application/json; charset=utf-8'
  $ctx.Response.ContentLength64 = $b.Length
  $ctx.Response.OutputStream.Write($b, 0, $b.Length)
}

$l = New-Object System.Net.HttpListener
$l.Prefixes.Add("http://localhost:$port/")
try { $l.Start() } catch { Write-Host "Nelze spustit server na portu $port (je obsazen?). $_"; Read-Host "Enter pro konec"; exit }
Write-Host "Simulator bezi na http://localhost:$port/  (okno nech otevrene, zavreni = konec)"
$st = Get-Status
if (-not $st.ok -and -not (Find-Clang)) {
  Write-Host ''
  Write-Host 'Pro preklad vlastniho C kodu je potreba zdarma prekladac LLVM (asi 400 MB, instaluje se jednou).'
  if (Get-Command winget -ErrorAction SilentlyContinue) {
    $a = Read-Host 'Nainstalovat ho ted automaticky? (A = ano, N = ne)'
    if ($a -match '^[AaYy]') {
      & winget install -e --id LLVM.LLVM --accept-package-agreements --accept-source-agreements
      $st = Get-Status
    }
  } else { Write-Host 'Stahni instalator z https://github.com/llvm/llvm-project/releases (soubor LLVM-...-win64.exe) a spust ho.' }
}
if ($st.ok) { Write-Host ('Prekladac: ' + $st.compiler) } else { Write-Host ('Prekladac zatim neni dostupny: ' + $st.why + ' Hotove ukazky a JavaScript funguji i tak.') }
Start-Process "http://localhost:$port/"
while ($l.IsListening) {
  $c = $l.GetContext()
  try {
    $path = $c.Request.Url.AbsolutePath
    if ($path -eq '/api/status') { Send-Json $c (Get-Status) }
    elseif ($path -eq '/api/compile' -and $c.Request.HttpMethod -eq 'POST') {
      $sr = New-Object System.IO.StreamReader($c.Request.InputStream, $utf8)
      $body = $sr.ReadToEnd()
      if ((Get-Status).ok) { Send-Json $c (Compile-Project $body) } else { Send-Json $c @{ ok = $false; log = (Get-Status).why } }
    }
    else {
      $p = [Uri]::UnescapeDataString($path).TrimStart('/')
      if ($p -eq '') { $p = 'index.html' }
      $f = [System.IO.Path]::GetFullPath((Join-Path $root $p))
      if ($f.StartsWith($root) -and (Test-Path $f -PathType Leaf)) {
        $b = [System.IO.File]::ReadAllBytes($f)
        $e = [System.IO.Path]::GetExtension($f).ToLower()
        $c.Response.ContentType = $(if ($mime.ContainsKey($e)) { $mime[$e] } else { 'application/octet-stream' })
        $c.Response.AddHeader('Cache-Control', 'no-cache')
        $c.Response.OutputStream.Write($b, 0, $b.Length)
      } else { $c.Response.StatusCode = 404 }
    }
  } catch { try { $c.Response.StatusCode = 500 } catch {} ; Write-Host ('Chyba: ' + $_) }
  $c.Response.Close()
}
