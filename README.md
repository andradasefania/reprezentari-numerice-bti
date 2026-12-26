# Reprezentări Numerice: C1, C2, BCD, Exces-3, Gray

Aplicație în terminal (CLI) scrisă în C care convertește numere întregi în reprezentările **C1**, **C2**, **BCD (8421)**, **Exces-3** și **Cod Gray**, fără a utiliza funcții predefinite de conversie.

## Funcționalități
- **C1 (Complement față de 1):** reprezentare binară pe $N$ biți cu inversarea biților pentru numere negative.
- **C2 (Complement față de 2):** C1 + 1 (adunare binară manuală) și tratarea cazului limită $-2^{N-1}$.
- **BCD (8421):** codificarea fiecărei cifre zecimale pe 4 biți.
- **Exces-3 (XS-3):** codificarea fiecărei cifre zecimale ca $(cifră + 3)$ pe 4 biți.
- **Cod Gray:** conversie din binar prin aplicarea operației XOR între biții adiacenți.
- **Afișare completă:** opțiune pentru afișarea simultană a tuturor reprezentărilor.

## Modul de rulare
```bash
gcc main.c -o convertor
./convertor