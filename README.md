# Symulator arkusza zleceń

Program C++17 przetwarza zlecenia dla jednego instrumentu w kolejności wierszy CSV.
Kupujący wybiera najniższą ofertę sprzedaży, a sprzedający najwyższą ofertę kupna.
Przy jednakowej cenie pierwszeństwo ma wcześniejsze zlecenie (FIFO).
Cenę transakcji wyznacza zlecenie już obecne w arkuszu.

## Uruchomienie

Windows z Visual Studio 2022, narzędziami C++ i CMake 3.21 lub nowszym.
W VS Code otwórz folder główny i naciśnij Ctrl+Shift+B. W PowerShellu możesz użyć:

```powershell
.\run.cmd
.\run.cmd examples\orders.csv
```

Skrypt kompiluje program, uruchamia testy i przetwarza wskazany plik.
Domyślnie używa examples/orders.csv. Po kompilacji sam program można wywołać
poleceniem `build\Release\order_book.exe examples\orders.csv`.
Opcja `--help` wyświetla składnię.

Na Linuksie z GCC lub Clang i CMake:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/order_book examples/orders.csv
```

## Format pliku

Zapisz plik w UTF-8. Zachowaj nagłówek, wszystkie przecinki i wielkość liter.
Pola mają prosty format bez spacji i cudzysłowów. Cena jest w groszach.

```csv
type,id,side,price_gr,quantity
LIMIT,1,SELL,10100,8
MARKET,2,BUY,,3
CANCEL,1,,,
```

- LIMIT wymaga ceny. Niewykonana część czeka w arkuszu.
- MARKET ma puste pole ceny. Niewykonana część wygasa (EXPIRED).
- CANCEL wskazuje ID aktywnego zlecenia. INACTIVE oznacza brak takiego zlecenia.
- Strona to BUY lub SELL. ID, ilość i podana cena muszą być dodatnimi liczbami całkowitymi.
  Raz przyjętego ID nie można użyć do nowego zlecenia.
- Błędny rekord zatrzymuje program z numerem wiersza i kodem wyjścia 1.

## Wynik przykładu

TRADE podaje ID zlecenia oczekującego (maker), ID przychodzącego (taker),
cenę i ilość. W examples/orders.csv powstają cztery transakcje na łącznie
14 sztuk. Po anulowaniu zlecenia 6 pozostają kupno 3 sztuk po 99,50 zł
(ID 7) i sprzedaż 6 sztuk po 101,00 zł (ID 1).

## Podział pracy

- Dominik Braun — interfejs OrderBook, silnik dopasowywania i testy silnika.
- Tomasz — odczyt CSV, konsola, dane przykładowe, CMake i instrukcja uruchomienia.
