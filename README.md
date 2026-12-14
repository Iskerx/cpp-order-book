# Silnik dopasowywania zleceń giełdowych w C++

**Dziedzina** — Rynki finansowe i systemy transakcyjne

**Temat** — Implementacja w C++ silnika dopasowywania zleceń giełdowych według priorytetu ceny i czasu

Propozycja projektu zaliczeniowego do akceptacji. Program konsolowy będzie symulował książkę zleceń (*order book*) dla jednego instrumentu. Zlecenia będą dopasowywane od najlepszej ceny, a przy tej samej cenie w kolejności ich przyjęcia.

## Plan realizacji

1. Zaimplementuję książkę zleceń kupna i sprzedaży z limitem ceny oraz ich anulowanie po identyfikatorze.
2. Dodam dopasowywanie zleceń i częściową realizację, z zachowaniem niewykonanej ilości w książce.
3. Przygotuję demonstrację na syntetycznych zleceniach w pliku CSV. Program wypisze zawarte transakcje i stan książki. Testy sprawdzą kolejność wykonania, częściową realizację i anulowanie.

## Podział pracy

- **Dominik Braun ([braundm](https://github.com/braundm))** — interfejs `OrderBook`, silnik dopasowywania zleceń według priorytetu ceny i czasu, anulowanie zleceń oraz testy silnika.
- **Tomasz ([Iskerx](https://github.com/Iskerx))** — walidacja dodatnich liczb całkowitych w polach CSV (`parsePositiveInt`), [oryginalny commit](https://github.com/braundm/cpp-order-book/commit/e0fe16e87f453f6de0a7f5b66706f860a6eae18d), scalony w [PR #2](https://github.com/braundm/cpp-order-book/pull/2). Pełny odczyt CSV i obsługa konsoli są jego częścią projektu i nie zostały jeszcze scalone.
