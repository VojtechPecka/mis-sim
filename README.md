# Virtuální deska MIS (PIC32MK)

Studentský simulátor desky z předmětu B1B14MIS: LED V1 až V24, tlačítka S1 až S8, potenciometr, kvadraturní enkodér,
osciloskop, servo a RTM terminál. Neoficiální pomůcka na zkoušení kódu, nenahrazuje test na skutečné desce.

## Spuštění
- **Windows:** dvojklik na `start.bat` (nepotřebuje Python).
- **Mac / Linux / Windows s Pythonem:** `python3 serve.py` a otevři http://localhost:8000.
- Dvojklik na `index.html` nestačí, prohlížeč by nenačetl soubory `.wasm`.

## Vlastní C projekt z MPLAB X
1. Překladač LLVM je zdarma a instaluje se jednou: `start.bat` ho při prvním spuštění nabídne nainstalovat sám (stačí odpovědět A). Ručně: Windows `winget install LLVM.LLVM`, Mac `brew install llvm lld`, Linux `apt install clang lld`.
2. V simulátoru otevři záložku **C projekt**, klikni na **Vybrat složku…** a vyber složku projektu (končí na `.X`)
   nebo celou složku `MPLABXProjects`. Simulátor najde projekty a složku jen čte.
3. **Přeložit a spustit.** Po uložení souboru v MPLAB X se projekt (v Chrome a Edge) sám přeloží a znovu spustí.

Přeloží se všechny `.c` ve složce projektu kromě `platformMainMK.c` a souborů s `main()`. Z projektu se používá jeho
`platformMIS32mk.h`. Knihovnu platformMIS a registry simulátor nahrazuje vlastní verzí ve složce `rt/`.

## Co to umí a neumí
Emulovaný je Timer 2 a OC16 s přerušením, tlačítka, LED, potenciometr, enkodér, PWM do serva a messenger (RTM).
Mapování LED V9 až V12 a kódování zpráv messengeru je odhad. Capture, ADC a další časovače nejsou emulované.
Pokud projekt volá funkci, kterou simulátor nemá, hlášení ji pojmenuje.
