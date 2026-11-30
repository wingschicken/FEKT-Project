# Restaurační systém

Konzolová aplikace v jazyce C pro přehlednou evidenci restaurací, jejich hodnocení a rychlé vyhledávání či řazení.

## Autoři
* **Stanislav Derkach**
* **Lukáš J. Bleeker**
* FEKT VUT v Brně (2026)

## Hlavní funkce
* **Správa podniků (CRUD):**
  * `P` — Přidání nové restaurace (název, lokalita, telefonní číslo).
  * `E` — Úprava existující restaurace (stiskem `Enter` lze ponechat původní hodnotu pole).
  * `S` — Smazání restaurace podle pořadového čísla včetně automatického uvolnění jejích hodnocení.
* **Hodnocení a recenze:**
  * `H` — Přidání bodového hodnocení v rozsahu `0–10` (podporuje desetinná čísla s čárkou i tečkou, např. `7,4` i `9.0`) a volitelného komentáře (max. 200 znaků).
  * `D` — Zobrazení karty vybrané restaurace včetně kompletního seznamu všech hodnocení a komentářů.
* **Přehled, vyhledávání a řazení:**
  * `Z` — Výpis všech uložených restaurací v dynamicky zarovnaných ASCII kartách s ukazatelem hvězdiček (`*`/`-`), průměrem a počtem hodnocení.
  * `N` — Vyhledávání podle textu v názvu nebo lokalitě (bez rozlišení velikosti písmen) v kombinaci s minimálním průměrným hodnocením.
  * `R` — Řazení databáze buď sestupně podle průměrného hodnocení (podniky bez hodnocení jsou řazeny na konec), nebo abecedně podle názvu.
  * `Q` — Bezpečné ukončení programu a uvolnění veškeré alokované paměti.

## Struktura projektu (`Project/CMakeProject1/`)
* `Restaurace.h` — Definice struktur `Restaurace` a `Hodnoceni`, konstant (`MAX_BODY = 10.0`, `POCET_HVEZD = 5`) a rozhraní funkcí.
* `Restaurace.c` — Vstupní bod aplikace (`main`), vykreslování hlavního menu, uživatelské dialogy a validace vstupů.
* `RestauraceDB.c` — Správa jednosměrně vázaných seznamů, výpočty průměrů, formátování karet, vyhledávání a řazení.
* `CMakeLists.txt` / `CMakePresets.json` — Konfigurace pro sestavení projektu pomocí CMake.

## Sestavení a spuštění (Visual Studio)
1. Otevřete Visual Studio a zvolte **File → Open → CMake...**
2. Vyberte soubor `Project/CMakeProject1/CMakeLists.txt`.
3. Po dokončení generování CMake spusťte aplikaci pomocí **Ctrl + F5** (nebo **F5**).

## Technické poznámky
* **Správa paměti:** Restaurace i jednotlivá hodnocení jsou uloženy v dynamicky alokovaných vázaných seznamech bez pevného limitu kapacity. Data existují po dobu běhu aplikace v operační paměti a při ukončení (`Q`) se kompletně uvolní.
* **Ochrana vstupů:** Všechny vstupy jsou načítány bezpečně přes `fgets` s kontrolou číselných intervalů a možností zrušit výběr zadáním `0`.
