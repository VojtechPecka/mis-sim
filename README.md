# Virtuální deska MIS (PIC32MK)

Studentský simulátor desky z předmětu **B1B14MIS – Mikroprocesory pro výkonové systémy** (ČVUT, Fakulta elektrotechnická): LED V1 až V24, tlačítka S1 až S8, potenciometr, kvadraturní enkodér,
osciloskop, servo a RTM terminál. Neoficiální pomůcka na zkoušení kódu, nenahrazuje test na skutečné desce.

## Co to je
Stránka, která se tváří jako deska s PIC32MK. Spustí tvůj C projekt z MPLAB X a ty vidíš, co by udělal na desce.

## Jak to spustit
**Bez instalace (stačí Chrome nebo Edge):** otevři **https://vojtechpecka.github.io/mis-sim/**. Překladač C se při prvním překladu stáhne sám (asi 30 MB, jednou) a pak se pamatuje. Nic neinstaluješ.

**Nikdy neotvírej `index.html` dvojklikem ze souboru.** Vyskočí „Failed to fetch“. Používej adresu výše.

## Jak spustit svůj projekt
1. Vpravo v záložce **Program → C projekt** klikni na **Vybrat složku** a vyber složku s projekty (obvykle `C:\Users\TvéJméno\MPLABXProjects`, kde TvéJméno je jméno tvého účtu ve Windows).
2. Vyber svůj projekt `.X`. Simulátor ho sám přeloží.
3. Klikni na **Spustit**.
4. Když v kódu něco změníš a uložíš, přeloží se znovu sám.

## Ovládání
- **S1–S8**: klikej myší nebo mačkej klávesy **1–8**.
- **Potenciometr**: knoflík, kolečko myši, posuvník, tlačítka ◀ ▶ nebo napsat číslo. K tomu rychlá tlačítka min / −1024 / 0 / +1024 / max.
- **Kodér**: šipky na klávesnici nebo tlačítka pod deskou. **S9** je stisk.
- **Záložky vpravo**: Servo, RTM terminál, Program, Konzole.
- **Když něco nejde**, koukni do záložky **Konzole**. Červená tečka znamená, že tam je chyba.

## Co C kód v simulátoru umí
- **Funkce desky** z `platformMIS32mk.h` (tlačítka, LED V1 až V24, potenciometr, kodér, PWM a servo, RTM terminál, messenger). Vyjmenované všechny, které hlavička obsahuje.
- **Standardní knihovna:** `stdio.h` (`printf` se vypisuje do záložky Konzole, `sprintf`, `snprintf`, `sscanf`), `stdlib.h` (`malloc`, `qsort`, `rand`, `atoi`, `strtol`, `itoa`…), `string.h`, `ctype.h`, `math.h` (`sin`, `cos`, `sqrt`, `pow`, `exp`, `log`, `atan2`… i verze `f` pro float), `time.h` (`clock`, `time`), `errno.h`, `assert.h`, `stdint.h`, `stdbool.h`, `limits.h`, `float.h`.
- **Registry:** časovač 2 a OC16 (PWM přerušení) fungují. Porty A až G (`TRISx`, `LATx`, `PORTx`, `ANSELx`), časovač 1 a IC1 až IC9 se jen přeloží, nic neovládají.
- **Nepodporované:** hlavičky ke knihovnám pro skutečný čip (`plib.h`, `peripheral/…`), ostatní periferie (ADC, UART, SPI…) přes registry (kód se přeloží, ale registry nic nedělají, simulátor na to upozorní) a C++.

## Pozor
- **Nekonečné smyčky** (`while(1)` mimo `main`) simulátor nepřeruší a stránka se zasekne. Funkce `runApplication()` se volá každou 1 ms sama, smyčku v ní nepotřebuješ. `main()` se v simulátoru nepouští.
- Projekt musí mít funkce `configApplication()` a `runApplication()` jako u projektů z předmětu.

## Nejčastější problémy
| Hláška | Co s tím |
|---|---|
| Failed to fetch | Otevřel jsi `index.html` dvojklikem ze souboru, nebo vypadlo připojení. Otevři https://vojtechpecka.github.io/mis-sim/ a obnov stránku (F5). |
| Nepodařilo se stáhnout překladač | Zkontroluj internet a zkus to znovu. Překladač se stahuje jen poprvé (asi 30 MB). |
| Projekt volá funkci X(), kterou simulátor nemá | Simulátor tuhle funkci zatím neumí. Napiš její název. |
| Nic se nezměnilo po aktualizaci | Stiskni **Ctrl+F5**. |

## Offline provoz (volitelné, Windows)
Hlavní způsob je adresa výše. Kdo chce simulátor bez internetu: stáhni repozitář (**Code → Download ZIP**), rozbal ho a spusť **`start.bat`**. Spustí lokální server a projekty překládá nainstalovaným clangem (LLVM). Při prvním spuštění se nabídne jeho instalace, na tu je potřeba internet jednou. Černé okno nezavírej, běží v něm server. Tahle cesta není na Windows důkladně ověřená, lokální server (`serve.py`) jsem testoval na Linuxu.

## Poznámky
- Složka `yowasp/` je překladač clang pro WebAssembly (projekt YoWASP, licence ISC). Stránka ho bere z internetu a když se to nepovede, z této složky.
- Složka `wasm/` jsou hotové přeložené ukázky.
- Hesla ani tokeny nikam nepiš.

## Autor a poděkování
- **Autor:** Vojtěch Pecka, student ČVUT FEL, předmět B1B14MIS (Mikroprocesory pro výkonové systémy).
- Vzniklo s pomocí Claude (Anthropic).
- Neoficiální studentský projekt: není součástí výuky a nevytvořila ho ani neschválila škola ani katedra. Deska K13114-DEP32 a knihovna platformMIS patří jejich autorům.
- Překladač C v prohlížeči: [YoWASP](https://yowasp.org/) (clang/LLVM), licence ISC.

## Poznámka k hlavičce čipu

Složka `rt/include/proc/` obsahuje zkrácenou hlavičku `p32mk1024mcf100.h` vygenerovanou z hlavičky čipu PIC32MK1024MCF100 (Microchip, balíček PIC32MK-MC_DFP). Copyright Microchip Technology Inc. zůstává v souboru. Díky ní mají všechny registry čipu stejná jména, bity a masky jako v MPLAB X. Simuluje se jen časovač 2, OC16 a deska MIS, ostatní registry jsou obyčejná paměť.
