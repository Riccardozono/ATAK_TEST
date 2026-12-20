# ATAK_TEST per Arma Reforger

Un telefono tattico pieghevole da montare sul plate carrier. Apri il supporto e abbassa lo sguardo per consultare la mappa sul display 3D, mantenendo visibile il mondo di gioco.

Il GPS segue il personaggio mentre si muove. Sul display trovi anche bussola, azimut, coordinate e quota. Puoi esplorare la mappa e salvare fino a **32 punti personali**. Tutto funziona dentro Arma Reforger, senza collegamenti a un telefono reale.

## Come usarlo

1. Indossa un plate carrier e cerca **ATAK - Portatelefono da petto** nell’arsenale dello scenario.
2. Aggancialo allo slot della patch frontale. Se il giubbotto non ha uno slot compatibile, cerca **Aggancia ATAK al giubbotto** nell’inventario.
3. Premi **Ctrl sinistro + P** e abbassa lo sguardo. Ripeti il comando per chiudere il supporto.

Per segnare una posizione, sposta la mappa finché il punto desiderato si trova al centro del mirino e premi **Invio**. Con **Ctrl sinistro + G** torni a seguire il personaggio. I punti sono locali e non vengono condivisi con la squadra.

## Comandi del telefono da petto

Nella tabella, **Ctrl** indica il tasto sinistro. Sul controller tieni premuto **RB** o **R1** mentre premi il secondo tasto.

| Azione | Tastiera | Xbox | PlayStation |
|---|---|---|---|
| Apri o chiudi | Ctrl + P | RB + Y | R1 + △ |
| Sposta la mappa | Frecce | Croce direzionale | Croce direzionale |
| Aumenta o riduci lo zoom | = / − | RB + ↑ / ↓ | R1 + ↑ / ↓ |
| Torna al GPS | Ctrl + G | RB + A | R1 + ✕ |
| Aggiungi un punto | Invio | RB + X | R1 + □ |
| Rimuovi l’ultimo punto | Backspace | RB + B | R1 + ○ |
| Regola l’inclinazione | Ctrl + Pag su / Pag giù | RB + → / ← | R1 + → / ← |
| Alterna lettura a 95° e 100° | Ctrl + U | RB + clic stick destro | R1 + R3 |
| Regola la luminosità | Ctrl + L | RB + clic stick sinistro | R1 + L3 |

Le combinazioni sono definite nella [configurazione dei comandi](Configs/System/chimeraInputCommon.conf). Le prove sono state eseguite su PC. Il funzionamento su console resta da verificare.

## Per chi prepara uno scenario

La repository contiene i sorgenti dell’addon per **Arma Reforger Workbench**. Per aprirli, installa le dipendenze indicate in [addon.gproj](addon.gproj), clona la repository e apri il progetto in Workbench.

| Dipendenza | ID |
|---|---|
| RHS Status Quo | `595F2BF2F44836FB` |
| RHS Content Pack 01 | `1337C0DE5DABBEEF` |
| RHS Content Pack 02 | `BADC0DEDABBEDA5E` |

Se l’oggetto manca dall’arsenale, verifica che il catalogo della fazione includa [ATK_ChestPhone.et](Prefabs/Items/ATAK/ATK_ChestPhone.et). Il [telefono portatile](Prefabs/Items/ATAK/ATAK_Phone.et) è un oggetto separato.

## Compatibilità verificata

Su Arland, in locale su PC, sono state provate 24 configurazioni attive dei cataloghi US e USSR di IMPER Arsenal. Venti usano la patch frontale e quattro il supporto alternativo. IMPER Arsenal non è una dipendenza dell’addon.

I GUID di queste voci nei cataloghi locali differivano da quelli della versione RHS installata. Per la prova sono stati usati i prefab RHS corrispondenti allo stesso percorso. La verifica non copre tutte le varianti né un server dedicato.
