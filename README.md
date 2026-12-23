# Virtuální deska MIS (PIC32MK)

Studentský simulátor desky z předmětu B1B14MIS: LED, tlačítka, potenciometr, enkodér, osciloskop, servo a RTM terminál.
Neoficiální pomůcka na zkoušení kódu, nenahrazuje test na skutečné desce.

## Spuštění
Online: otevři `index.html` přes webový server (soubor `.wasm` se z disku dvojklikem nenačte).
Lokálně (Windows): dvojklik na `start.bat` (bez Pythonu). Jinak `python3 -m http.server 8000`.
GitHub Pages: Settings, Pages, Deploy from a branch, main, / (root).

## Co to umí
- JS ukázky se jmény funkcí z platformMIS.
- C projekty (PLC, PWM, DEK, RTM, FLT) přeložené do WebAssembly (složka `wasm/`).
- Emulovaný Timer 2 a OC16 s přerušením.

## Omezení
Mapování LED (V9 až V12), kódování zpráv messengeru a časování jsou odhad. Další periferie (Capture, ADC, další časovače) nejsou emulované.
