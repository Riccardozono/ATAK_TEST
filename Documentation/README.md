# ATAK_TEST

Telefono tattico per Arma Reforger con mappa nativa del terreno. Il supporto da petto è un oggetto separato con cerniera alla base e misura circa 14,4 × 8,6 × 3,0 cm da chiuso, compresi i passanti.

## Utilizzo multiplayer

Per una pubblicazione usare la copia pulita, senza missione dimostrativa, personaggio, log e vecchio JPC. Il GUID del progetto è `6ABEEE8A11ADA200`. Il 13 dicembre 2026 il Workshop non lo trovava. Attendere la disponibilità effettiva prima di inserirlo in game.mods. I materiali del telefono richiedono una verifica dei diritti prima della distribuzione.

L'interfaccia, l'angolo del supporto, il gesto e i punti personali sono locali. Il montaggio su patch dipende dall'inventario RHS. Non è stato svolto un collaudo con due utenti. I controlli e i limiti sono in `Docs/VALIDAZIONE.md`.

## Oggetti e arsenale

- **ATAK - Portatelefono da petto** si trova in **Equipaggiamento** e si monta sul giubbotto che indossi.
- **ATAK Phone**: versione impugnabile, separata dal supporto da petto.

I due oggetti sono elencati nei cataloghi USA, USSR, USMC, FIA, ION, MSV e FFA. La disponibilità dipende dai filtri dell'arsenale e dello scenario.

## Uso del telefono sul petto

1. Prendere **ATAK - Portatelefono da petto** e indossare il giubbotto scelto. Sui carrier RHS con slot frontale, trascinare l'oggetto nello slot patch o usare l'azione di aggancio dell'inventario. Gli slot supportati sono `ChestVelcro` e `TopChestVelctro`, con il nome usato da RHS.
2. Sui giubbotti senza slot patch compatibile, selezionare **Aggancia ATAK al giubbotto** nelle azioni del telefono in inventario. **Sgancia ATAK dal giubbotto** lo rimuove dalla visuale. L'aggancio alternativo vale per il giocatore locale durante la sessione.
3. Premere **Ctrl sinistro + P** per aprire o richiudere il supporto. Abbassare lo sguardo in prima persona per leggere il display. Il tasto si può cambiare in Impostazioni > Controlli > ATAK.
4. Con ATAK aperto, usare **Ctrl sinistro + PagSu** e **Ctrl sinistro + PagGiù** per cambiare l'inclinazione da 65° a 105°, a scatti di 5°. Il valore compare sul display e viene riusato alla riapertura.

La mano sinistra accompagna la cerniera durante apertura e chiusura quando è disponibile. Al rilascio riprende la posa del personaggio.

Rimuovere il telefono dallo slot frontale libera il petto e disattiva il comando di apertura.

### Mappa

- **+ / −** cambiano l'ingrandimento.
- **Ctrl sinistro + G** centra la mappa sul giocatore e riattiva il GPS.
- **Frecce** spostano la mappa.
- **Invio** crea un punto al centro della mappa.
- **Backspace** elimina l'ultimo punto.

Fino a 32 punti personali nella sessione del processo client. Nessuna condivisione o persistenza su disco.

## Workbench

Il progetto attivo è [ATAK_TEST](<Addon/ATAK_TEST/addon.gproj>). Il pacchetto aggiunge equipaggiamento agli scenari esistenti. La missione dimostrativa di Arland e il vecchio avvio automatico sono conservati nella copia precedente in Archivio. Per eventuali prove locali usare Arland in Workbench offline. Non avviare un server di prova.

## Dipendenze

- Arma Reforger `58D0FB3206B6F859`
- RHS Content Pack 01 `1337C0DE5DABBEEF`
- RHS Content Pack 02 `BADC0DEDABBEDA5E`
- RHS: Status Quo Core `595F2BF2F44836FB`

Nessuna dipendenza da IMPER_TECHNOLOGIES o IMPER_ATAK_TEST. I prefab RHS restano riferimenti alle dipendenze: non sono copiati o modificati nei pacchetti RHS.

## Implementazione e limiti

Il supporto usa gli slot patch esposti dal giubbotto originale. L'aggancio alternativo usa il modello del telefono alla profondità del giubbotto indossato. Il telefono ruota intorno alla cerniera inferiore. La posizione del supporto va verificata per ogni modello di giubbotto di terze parti.

Mappa, GPS, punti e comandi sono renderizzati nel materiale del display. Il giocatore usa la camera normale e il mouse mantiene il controllo dello sguardo. La chiusura del supporto libera la mappa nativa.

## Risorse principali

- Supporto: `Prefabs/Items/ATAK/ATK_ChestPhone.et`
- Modelli: `Assets/ATAK/ChestMount/ATK_ChestBase.xob` e `ATK_ChestPanel.xob`
- Telefono impugnabile: `Prefabs/Items/ATAK/ATAK_Phone.et`
- Schermo 3D: `UI/Layouts/ATAK/PhoneScreen.layout`
- Codice: `Scripts/Game/ATAK/`
- Lista arsenale condivisa: `Configs/ATAK/ATAK_ArsenalItems.conf`
- Verifiche e problemi aperti: `Docs/VALIDAZIONE.md`
- Provenienza: `Docs/asset-provenance.json.txt`

Il telefono usa la base e le texture locali di IMPER_TECHNOLOGIES, con nuovi dettagli modellati per fotocamere, presa, tasti, griglie e USB‑C. La culla, la piastra e le texture del supporto sono originali. Il manifesto documenta la provenienza e gli hash delle risorse.


