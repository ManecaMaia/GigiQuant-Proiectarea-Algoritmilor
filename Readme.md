Manager de portofoiliu la GigiQuant

Proiectul este organizat în mai multe fișiere precum:
1.'test.c' - conține funcția principală (main);Aceasta se ocupă de citirea argumentelor,deschiderea si inchiderea fișierelor și de apelarea fiecărui task in funcție de numele fișierului primit(exemplu:daca vede data1.in pana la data5.in apelează task-ul 1)

2.'biblioteca.h' - Sunt definite aici structurile esențiale pentru toate task-urile(Node,Arbitraj,Stiva,CoadaNode,Coada,StockList,TreeNode,Fractie) si prototipurile funcțiilor

3.'biblioteca.c' - Rezolvare Task1 + funcțiile de adăugare si alocare în liste

4.'biblioteca2.c' - Rezolvare Task2 + funcțiile de bază pentru stivă(push,pop) și pentru coadă(enCoada)

5.'biblioteca3.c' - Rezolvare Task3 + algoritmi de arbori(inserare,parcurgere cale,oglindire)

6.'biblioteca4.c' - Rezolvare Task4 + operații pentru fracții(cmmdc,adunarea si înmulțirea)

7.'Makefile'- Fișier pentru rularea si automatizarea compilării

Descriere task-uri:

Task1:
Evaluează performanța investițiilor prin calculul randamentului mediu,volatilitatea și indicatorul Sharpe Ratio.Se citesc prețurile,se calculează randamentul zilnic pe baza nodului curent si pe cel anterior urmând să se calculeze media și volatilitatea
Se folosesc liste simplu înlănțuite 

Task2:
Se identifică oportunitățile de arbitraj ,comparând prețurile din 3 piete diferite.Dacă între 2 piețe prețul este identic,iar pe în a 3-a diferă,înseamnă că se poate cumpăra într-o parte mai ieftin și se poate vinde la celalate mai scump
Se folosec 3 stive(una pentru fiecare piață) și o coadă.Cele 3 stive sunt pentru păstrarea prețurilor si coada pentru oportunitățiile gasite

Task3:
Găsește perechi de acțiuni oglindite(când una scade,cealaltă crește) pentru o crea un portofoliu stabil in care riscurile se anulează.Dacă prețul unei acțiuni scade comparati cu ziua anterioară merge în partea stângă a arborelui,iar daca crește,acesta se duce pe partea dreaptă.Ulterior parcurgem in oglindă pentru a găsi acțiunea opusă
Se folosește un arbore binar de căutare

Task4:
Împarte în intervale fix,în stări(exemplu:100-101) apoi calculând probabilitatea ca o acțiune să ajungă de la un preț de start la un preț țintă într-un număr de K zile
Se folosește matricea de adiacență(tranziție)

Avem de asemenea și un Task bonus:
Aici se folosește integrarea API Yahoo Finance ce conectează direct programul(de la Task1,putând fi folosit oricare din cele 4 task-uri) la date reale aflate în piață (nemaifiind nevoie de fișierele de input)
Funcția 'get_open_prices' descarcă automat istoricul prețurilor de deschidere pentru rezolvarea task-ului aplicat


Complilarea și rularea codului:
Se deschide terminalul în folder-ul proiectului și se rulează comanda cu gcc unde de adaugă toate fișierele .c avute(aflate in src),sau cu comada make având Makefile-ul
'test' este executabilul:

gcc -g -o test src/test.c src/biblioteca.c src/biblioteca2.c src/biblioteca3.c src/biblioteca4.c -lm 

sau 

make

Apoi pentru a rula checker-ul avut pentru verificarea rezultatelor prin ref-urile avute si out-urile create folosim:

./checker-linux-amd64 (pentru modul normal)
./checker-linux-amd64 -i(pentru modul interactiv)

