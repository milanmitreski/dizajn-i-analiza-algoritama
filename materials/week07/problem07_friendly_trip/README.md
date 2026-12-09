# Prijateljsko putovanje

Zadatak sa drugog domaćeg zadatka u školskoj 2025/2026. godini.

## Tekst zadatka

Tri prijatelja, $A$, $B$ i $C$, planiraju zajedničko putovanje. Prijatelj $A$ poseduje automobil i započinje putovanje iz jednog grada, sa ciljem da stigne do unapred zadatog odredišta. Između gradova postoje putevi, pri čemu je za svaki put poznata cena putovanja. Tokom putovanja, $A$ mora usput da pokupi prijatelje $B$ i $C$. Preuzimanje prijatelja moguće je isključivo prolaskom kroz tačno određene puteve, pri čemu se $B$ i $C$ preuzimaju na različitim putevima. Redosled preuzimanja prijatelja nije unapred određen. Odrediti najmanju moguću cenu putovanja od početnog grada do krajnjeg odredišta uz uslov da je potrebno pokupiti $B$ i $C$.

## Opis ulaza

Na standardni ulaz se prvo unose brojevi $n$ - broj gradova i $m$ - broj puteva. U narednih $m$ linija dati su podaci o putevima između gradova u obliku `u v w`, što označava da između gradova $u$ i $v$ postoji put sa cenom putovanja $w$. U sledećoj liniji data su dva cela broja $s$ i $t$ koji redom predstavljaju grad iz kog prijatelj $A$ polazi i grad u koji treba da stigne. U poslednje dve linije data su po dva cela broja `u1 v1` i `u2 v2`, koji označavaju puteve na kojima je potrebno pokupiti prijatelje $B$ i $C$.

## Opis izlaza

Na standardni izlaz ispisati najmanju moguću cenu putovanja.

## Primer

### Ulaz

```
10 14
1 2 4
1 3 2
2 4 7
3 4 3
3 5 6
4 6 1
5 6 2
6 7 3
7 10 5
6 8 4
8 9 1
9 10 2
5 9 8
2 5 5
1 10
3 4
6 7
```

### Izlaz

```
14
```
