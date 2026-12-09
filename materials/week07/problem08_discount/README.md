# Popust

## Tekst zadatka

Dato je $n$ gradova, označenih brojevima od $0$ do $n-1$, i $m$ jednosmernih letova između njih. Za svaki let poznata je njegova cena. Putnik poseduje jedan kupon kojim cenu jednog leta na svom putu može da prepolovi (celobrojno deljenje sa $2$). Odrediti najmanju cenu putovanja od grada $s$ do grada $t$.

## Opis ulaza

Na standardni ulaz unose se brojevi $n$ i $m$ ($2 \le n \le 10^5$, $1 \le m \le 2 \cdot 10^5$), a nakon toga $m$ trojki `u v w`, koje označavaju da postoji let od grada $u$ do grada $v$ sa cenom $w$ ($1 \le w \le 10^4$). U poslednjoj liniji unose se brojevi $s$ i $t$ ($0 \le s, t \le n-1$), koji redom predstavljaju početni i krajnji grad putovanja. Garantuje se da postoji put od grada $s$ do grada $t$.

## Opis izlaza

Na standardni izlaz ispisati najmanju cenu putovanja od grada $s$ do grada $t$.

## Primer

### Ulaz

```
4 5
0 1 10
1 3 10
0 2 4
2 3 30
0 3 50
0 3
```

### Izlaz

```
15
```

### Objašnjenje

Put $0 \to 1 \to 3$, uz kupon iskorišćen na jednom od dva leta, košta $10 + 5 = 15$. Direktan let uz kupon košta $25$, a put preko grada $2$ košta $4 + 15 = 19$.
