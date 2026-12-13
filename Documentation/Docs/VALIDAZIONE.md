# ATAK_TEST - verifiche locali

## 13 dicembre 2026 · Pulizia e preparazione Workshop

- Nessuna pubblicazione autorizzata. Nessun server avviato durante questa pulizia. Progetto attivo in Addon/ATAK_TEST con GUID invariato 6ABEEE8A11ADA200. Le cartelle operative sono Assets, Configs, Prefabs, Scripts e UI. Rimossi demo, vecchio JPC, vecchia interfaccia, supporto fisso, cartella vuota EnfusionMCP, diagnostica e texture statiche Phone_Emission_BCR e Phone_Emission_NMO. Il materiale Phone_Emission e i due schermi dinamici restano nella mod. La texture BCR necessaria al render separato è in .codex-atak/riferimenti.
- Percorsi relativi a repository root. Pubblicazione/Workshop contiene scheda, testi e tre render PNG sotto 2 MB. Pubblicazione/PC contiene il pacchetto compilato e il frammento game.mods.json. Pubblicazione/Archivi contiene gli ZIP PC e Workbench con impronte SHA-256. Documentazione/Docs contiene la provenienza e i log pertinenti. Archivio/ATAK_preparazione_20261213.zip è una copia privata con 535 file verificati prima della pulizia. Sostituisce i vecchi percorsi di test e dei backup. Le indicazioni precedenti sotto questa sezione sono storiche.
- Il Workbench 1.9.0.42 ha registrato Packaging project successful alle 17:52:30.706 in Documentazione/Docs/Build-20261213.log. data.pak è passato da 221.534.273 a 187.979.062 byte. Il log riporta anche un riferimento RHS a Language/rhs_localization.st e Resource leaks alla chiusura. Non si può attribuire la causa alla mod da questi dati. Controllo Workshop con zero errori e due avvisi per autore e versione. Dipendenze risolte 4/4. Script .codex-atak/check-release.py superato per 37 risorse, 12 comandi e sette cataloghi. ZIP verificati con CRC e confronto SHA-256 per file. Nessun nuovo collaudo di gioco o multiplayer.
- Autore e licenza da definire, versione 1.0.0 solo proposta. Diritti delle risorse di partenza del telefono non verificati. Non inserire l'ID nella configurazione operativa finché non è disponibile sul Workshop. [Guida Bohemia](https://community.bistudio.com/wiki/Arma_Reforger%3AMod_Publishing_Process).

## 13 dicembre 2026 · Pacchetto PC per integrazione su server esistente

- Vincolo dell'utente per le prossime prove — non creare o avviare un server di prova. Dopo la richiesta è stato fermato il processo di controllo e sono stati rimossi server temporaneo, SteamCMD, profili, copie RHS e configurazioni di test. Non risultano processi server attivi. Nessun caricamento del progetto sul Workshop.
- Nel progetto ATAK_TEST sono stati aggiunti controlli sul giocatore locale, disattivazione degli aggiornamenti del display inattivo, controlli ridotti per gli accessori remoti e pulizia dei riferimenti all'interfaccia. La demo è limitata al Workbench offline. La build separata esclude anche la sua classe, la missione, i prefab di prova, i log, la vecchia mappa a schermo intero e il JPC personalizzato.
- Workbench 1.9.0.42 ha compilato e impacchettato il progetto. Verificati 39 descrittori, 12 comandi con registrazione e rimozione, sette riferimenti di catalogo e hash dei file. Il controllo in PowerShell 7 accetta l'elenco completo e rifiuta i duplicati e l'ID ATAK mancante. Windows PowerShell 5.1 ha bloccato lo script, nessuna policy modificata.
- Prima della richiesta di stop, il caricamento diretto del pacchetto locale su Arland ha raggiunto lo stato online con ATAKTEST e i tre moduli RHS 0.17.5281. La modalità -server ha ascoltato temporaneamente su 0.0.0.0:2001 malgrado il parametro di loopback, poi è stata arrestata. Il controllo su loopback con il solo RHS ha raggiunto lo stato online. L'avvio tramite configurazione con ATAK è stato invece rifiutato dal Workshop per ID 6ABEEE8A11ADA200 non trovato. Restano da verificare i diritti delle risorse originali del telefono, la pubblicazione, l'accesso e lo scambio dell'oggetto fra due client. Angolo, mano, aggancio alternativo e marker restano locali.
- File in repository root — ATAK_TEST-PC-20261213.zip e ATAK_TEST-Workbench-20261213.zip, controllati via CRC con SHA-256 a fianco. Istruzioni in ATAK_Server/LEGGIMI.md. ATAK_Server/game.mods.json è un frammento da integrare solo dopo pubblicazione e riscontro del download. Estratti in .codex-atak/dedicated/evidence.txt e log build in .codex-atak/dedicated/wb1/logs/logs_2026-12-13_17-39-40/console.log. [Bohemia, pubblicazione](https://community.bistudio.com/wiki/Arma_Reforger%3AMod_Publishing_Process).

## 12 dicembre 2026 · Passanti, movimento e display

- Base aggiornata in Assets/ATAK/ChestMount/ATK_ChestBase.fbx e ricompilata alle 23:01:55. Aggiunti passanti, bordi e rilievi sul fermo. Lo spessore chiuso passa da 26,5 a 29,9 mm sul lato del giubbotto. Il pannello mantiene le UV e i nove controlli sul vetro da 65° a 105° non rilevano ostacoli. Sorgente e verifica in .codex-atak/art/ATK_ChestHinge.blend e ATAK_Cradle_Validation.json. Copia precedente in .codex-atak/backups/20261212-fit-ui.
- Scripts/Game/ATAK/ATK_PhoneDisplayComponent.c gestisce l'arco della mano, l'accelerazione graduale, la durata secondo l'angolo e gli avvisi temporanei sui punti. UI/Layouts/ATAK/PhoneScreen.layout usa 388 pixel verticali di mappa invece di 359 e una barra comandi unica.
- Arland, JPC Multicam RHS, Workbench 1.9.0.42. Osservati display fisico, GPS e punto P1. La demo registra mano attiva a 27° e 52°, aggiunta e annullamento, chiusura, riapertura, spostamento e inclinazione a 95°. Log logs/logs_2026-12-12_22-55-10/console.log dalle 23:03:39 alle 23:03:56. L'avviso Resources are leaking al reload è stato ignorato e resta da diagnosticare. Il margine destro resta parzialmente fuori campo nel riquadro di prova. Da verificare gesti completi, tutti gli avvisi, altri giubbotti e multiplayer.

## 12 dicembre 2026 · Telefono e supporto 3D

- Il log del 1–2 dicembre registra la prova su ATAK_Arland.ent in Workbench 1.9.0.42, versione ancora installata il 12 dicembre. Dopo la compilazione di telefono e pannello (righe 614–620), la demo ha rilevato il montaggio separato su ChestVelcro del JPC Multicam RHS, il display fisico in prima persona, il gesto della mano, aggiunta e annullamento di un punto, chiusura, riapertura e inclinazione a 95° (682–711). Fonte locale in ArmaReforgerWorkbench/logs/logs_2026-12-01_23-46-38/console.log.
- Il 12 dicembre il controllo .codex-atak/check-compiled-assets.py in repository root ha confermato 42 hash SHA-256 e i sei riferimenti BCR/NMO dei materiali rispetto ai metadati e ai file EDDS. Gli errori iniziali di importazione restano nel log. Il test era già avvenuto nella sessione precedente.
- Le anteprime in .codex-atak/art sono render Blender. ATAK_Cradle_Validation.json riporta zero ostacoli lungo le normali delle 166 facce del vetro da 65° a 105° a passi di 5°.
- Nuova prova del 12 dicembre su Arland, Workbench 1.9.0.42. In prima persona sul JPC Multicam RHS ho osservato la culla chiusa e poi aperta con mappa orientata correttamente, punto P1 e inclinazione 95°. La scena resta visibile attorno al telefono. Nel riquadro quasi quadrato del World Editor il margine destro del telefono risulta in parte tagliato. Il log ArmaReforgerWorkbench/logs/logs_2026-12-12_22-55-10/console.log (604–633) registra anche il gesto della mano e gli eventi automatici della demo. Nessuna verifica manuale dei tasti, di altri giubbotti o del multiplayer in questa prova.

## 24 novembre 2026 · Accessorio separato compatibile con i giubbotti originali

- Il portatelefono `ATK_ChestPhone.et` è un oggetto separato in **Equipaggiamento**. Su Arland, `SCR_ArsenalComponent.GetAvailablePrefabs` lo ha restituito negli arsenali USA e FIA. Il vecchio JPC ATAK è stato rimosso dalla lista condivisa, mantenendo il prefab per gli scenari esistenti.
- Su Arland in Workbench 1.9.0.37, il personaggio di prova ha raccolto l'oggetto e usato l'azione d'inventario per montarlo su `ChestVelcro` del JPC Multicam originale. Sono stati osservati mappa, GPS e marker sulla scocca in prima persona. Gli eventi del motore hanno verificato apertura, chiusura, gesto della mano, aggiunta e annullamento del marker e inclinazione a 95°.
- Sul PASGT originale, privo di slot patch, l'azione **Aggancia ATAK al giubbotto** ha collegato il modello al personaggio. La posizione `-0.016 0.291 0.136` provata sul PASGT a 90° lascia visibili mappa e comandi inferiori. Il distacco del PASGT ha chiuso il display lasciando il telefono in inventario.
- L'azione nativa RHS ha trasferito lo stesso oggetto al PC Gen III Rifleman originale sullo slot `TopChestVelctro`. Il posizionamento del telefono sopra la tasca admin è stato rilevato nel log e il display è stato osservato in prima persona.
- Entrambi i percorsi lasciano i prefab originali dei giubbotti intatti. L'aggancio alternativo per i giubbotti senza slot è locale al giocatore e dura per la sessione. Restano da verificare il multiplayer, la pressione fisica dei tasti per questa build e il posizionamento su altri modelli o configurazioni di tasche.

Sessione `logs_2026-11-24_16-01-00/console.log`. Arsenali alle righe 645–646, trasferimento al PC Gen III e apertura 1080–1097. Dopo la ricarica finale, ripetuti l'aggancio sul JPC e l'aggancio sul PASGT con mappa e comandi leggibili alle righe 1455–1503.

## 24 novembre 2026 · Portatelefono compatto sul JPC

- La variante precedente avanzava lo slot di 60 mm rispetto alla patch RHS. Il nuovo modello usa una sola piastra sagomata, due agganci posteriori e una cerniera bassa con perno a 12 mm dal piano della piastra. Ingombro da chiuso misurato in Blender di 144,4 × 86 × 26,3 mm, rispetto a 184,4 × 114 × 60,9 mm.
- Il montaggio conserva lo slot `ChestVelcro` e l'orientamento RHS. Il posizionamento segue la parte superiore del JPC e porta la cerniera sopra le tasche. Base e pannello restano entità collegate, con il vetro vivo sul pannello. Workbench ha reimportato i due FBX con gli stessi riferimenti XOB.
- Su Arland, usando lo slot all'altezza originale, le tasche coprivano la cerniera e parte della mappa. Con il prefab finale ricaricato, la vista da tre quarti mostra entrambi gli snodi e il motore conferma l'aggancio a `ChestVelcro`. A 95°, nella camera del giocatore, sono leggibili mappa, GPS, marker e barra inferiore. Il gesto della mano e il ciclo di apertura, chiusura e riapertura sono stati verificati con i comandi del motore.

Riferimenti fotografici [Juggernaut Armor Mount](https://juggernautcase.com/products/armor-mount.html) e [Kägwerks Operators Kit](https://kagwerks.com/operators-kit/). Log `logs_2026-11-24_09-18-46/console.log`, importazione dalla riga 1722, collaudo finale dalla riga 2735 e riscontro dell'aggancio alla riga 2760.

## 24 novembre 2026 · Scocca, gesto e inclinazione

- Workbench 1.9.0.37 ha importato i due modelli aggiornati. La base è più sottile e il pannello ha paracolpi, fissaggi incassati e una presa sul bordo. Il vetro mantiene la mappatura UV precedente.
- Il controllo geometrico in Blender ha verificato tutti i nove scatti da 65° a 105°. Base e scocca non intercettano le 47.871 traiettorie simulate verso il vetro. Il controllo riguarda la sola geometria dell'accessorio.
- Dopo l'autorizzazione del Workbench, Arland ha confermato l'apertura, la chiusura, la camera nativa in prima persona e la mappa sul vetro. Il sottografo iniziale non accettava il bersaglio della mano. La posa finale applica due rotazioni locali al braccio sinistro del personaggio e ripristina gli offset al rilascio.
- In prima persona, con l'apertura rallentata durante il collaudo, la mano è visibile al bordo mentre la mappa rimane leggibile. I campioni in apertura a 57° e in chiusura a 37° riportano 0 cm arrotondati tra il polso e il bersaglio.
- Con i comandi del motore sono stati verificati gli scatti di 5°, entrambi i limiti (65° e 105°) e il riutilizzo dei 65° dopo chiusura e riapertura. In prima persona a 65° sono visibili mappa, GPS e P1. Il motore ha restituito le associazioni `KC_LCONTROL + KC_PRIOR/KC_NEXT`. La pressione da tastiera fisica resta da provare su questa versione.

Log dell'importazione `logs_2026-11-24_07-48-40/console.log`, righe 677–681. La sessione `logs_2026-11-24_09-18-46/console.log` documenta la presa rallentata alla riga 1073, la prova dei finecorsa dalle 1077 e il collaudo della versione finale dalle 1623.

## 24 novembre 2026 · Arland, Workbench 1.9.0.37

- La sequenza di prova ha aperto, chiuso e riaperto l'ATAK sul JPC. Il motore ha mantenuto la camera del giocatore in prima persona. Con i comandi del motore il contatore è passato da zero a uno e di nuovo a zero.
- Dopo un ridimensionamento, il punto salvato era fuori dall'area visibile. Il log registra proiezione `688,573` per un'area di circa `552 × 198` pixel. La mappa ora conserva il centro in coordinate del mondo e ricalcola lo zoom quando cambiano le dimensioni del display.
- Con la correzione attiva, il telefono mostra mappa, GPS e P1 in prima persona. P1 è rimasto leggibile sulla mappa dopo l'allargamento della finestra Workbench da `2243 × 1440` a `2560 × 1440`. Il log registra il ripristino della vista dopo il ridimensionamento.
- L'apertura e la chiusura sono state provate con i comandi del motore. La pressione fisica di Ctrl+P resta da verificare.

Log Workbench della riproduzione in `logs_2026-11-24_07-41-22`. Collaudo della correzione in `logs_2026-11-24_07-48-40`, dalle 08:59.

## 19 novembre 2026 · Arland, Workbench 1.9.0.37

- Selezionato lo scenario `worlds/ATAK/ATAK_Arland.ent`. Il personaggio locale ha indossato il JPC ATAK con RHS Core e Content Pack 01/02.
- Nelle prove intermedie il display rigido ha mostrato terreno, griglia e GPS nel vetro. La prima prova ha evidenziato una specchiatura e una fascia che copriva parte dello schermo. La seconda prova ha mostrato la mappa nel verso corretto e libera dalla fascia. In quelle prove era ancora presente una camera ravvicinata.
- Gli script della versione incernierata compilano. Workbench ha generato i due XOB alle 18:57 e le assegnazioni ai materiali sono state controllate. Il supporto è configurato per aprirsi e chiudersi mantenendo la camera del giocatore.
- Dopo l'autorizzazione nel Workbench, la prima prova del supporto incernierato su Arland ha raggiunto cerniera aperta, mappa attiva e camera del giocatore in prima persona. Guardando in basso il vetro mostrava la mappa nel verso corretto, con parte del display coperta dalla staffa.
- La staffa è stata accorciata sotto la cerniera e il nuovo modello è stato importato. Il successivo avvio è in attesa dell'autorizzazione del Workbench per `SCR_ArsenalManagerComponent.c:1101`.

Log Workbench delle prove intermedie in `logs_2026-11-19_18-38-08` e `logs_2026-11-19_18-44-44`. Primo collaudo della cerniera in `logs_2026-11-19_18-52-20`. Avvio della variante a staffa bassa in `logs_2026-11-19_19-06-38`.

## Storico · 2 novembre 2026

Ambiente: Arma Reforger Workbench 1.8.0.13, Windows, configurazione WORKBENCH, Arland Game Master, RHS Core + Content Pack 01/02 installati. Nessuna pubblicazione eseguita.

## Risultati osservati

- Importazione FBX `ATK_ChestMount`: completata dal Workbench, modello `.xob` generato con cinque materiali e un collider. Supporto rigido in posizione orizzontale, dimensioni circa 17.75 x 9.2 x 2.5 cm.
- Script ATAK e classi RHS: compilazione nativa completata. Successo rilevato nello Script Editor e nel log di avvio; presenti avvisi di API obsolete del gioco e di RHS, senza errori di compilazione ATAK.
- Il JPC RHS Multicam esiste nei pacchetti installati: prefab `{4A11957AAD447582}Prefabs/Characters/Vests/Vest_JPC/Vest_JPC_MC.et`. La variante ATAK eredita questo prefab.
- Telefono/supporto visibile sul petto del personaggio nell'inventario runtime. Il controllo nativo ha restituito `ATAK WORN CHECK=1`, slot `ChestVelcro`, storage `RHS_ClothNodeStorageComponent`.
- Sono stati caricati e ispezionati i cataloghi risolti USA, USSR, USMC, ION, MSV, FFA: tutte le liste originali preservate e lista ATAK aggiunta con tre oggetti. Tutti i 18 riferimenti ai prefab (3 per catalogo) risultavano validi. Totale liste risolte: 12, 11, 10, 9, 10, 8 rispettivamente.
- L'arsenale USA runtime ha restituito tutti e tre i prefab tramite `SCR_ArsenalComponent.GetAvailablePrefabs`: telefono impugnabile, supporto da petto, JPC ATAK.
- Menu ATAK aperto in partita tramite console nativa: terreno Arland renderizzato, griglia e GPS visibili. Verificati clic su ZOOM+, EST, GPS, + PUNTO, ANNULLA, ESCI. Il punto P1 e apparso al centro, si e spostato coerentemente durante il pan ed e scomparso con ANNULLA; contatore 0 -> 1 -> 0.
- Dopo avvio pulito con `-addonsDir`, il motore ha registrato 709 azioni; `GetActionKeybinding(ATK_OpenMountedPhone)` restituisce 1 con `keyboard:KC_P`, `keyboard:KC_LCONTROL`. Il componente indossato restituisce `WORN=1`, event mask 8 e contesto `ATK_PhoneContext` attivo.
- Prova separata della catena input: sul personaggio con JPC ATAK, menu iniziale NULL e contesto attivo, `SetActionValue("ATK_OpenMountedPhone", 1)` dalla console nativa ha aperto il menu con mappa/GPS. Nessuna chiamata diretta a OpenMenu in questa prova finale.
- L'utente ha confermato il 2026-11-02: premendo Ctrl sinistro + P nella partita del Workbench, la mappa si apre. Questa e una verifica manuale riferita dall'utente; la pressione simulata non aveva dato un risultato osservabile. Chiusura con ESCI osservata direttamente; chiusura con la stessa combinazione ancora non collaudata.
- Texture BCR uniformi originali del supporto/display importate dal Workbench: Build successful per entrambi i PNG e per i tre materiali. Anteprima frontale del personaggio: supporto e display scuri visibili sul petto. Non equivale a collaudo di tutte le condizioni di illuminazione.
- Controllo finale su disco: tutti i 16 hash SHA-256 del supporto coincidono con il manifesto di provenienza. Nessun riferimento a IMPER_TECHNOLOGIES o IMPER_ATAK_TEST nei 28 file di testo runtime controllati (`.gproj`, `.c`, `.et`, `.conf`, `.layout`, `.emat`).
- Su richiesta, il livello `Backdrop` a schermo intero del menu telefono e stato reso trasparente (`alpha=0`), lasciando il telefono centrato sopra la partita. La modifica e presente nel layout; la resa runtime dopo il cambio non e stata verificata.

## Verifiche mancanti

Chiusura tramite Ctrl+P e rimappatura della categoria ATAK nell'interfaccia Controlli non ancora collaudate. Le azioni aggiuntive nell'inventario sono implementate ma non verificate: il clic destro trasferisce l'oggetto.

## Limiti

- Interfaccia mappa sovrapposta; nessuna mappa dal vivo sullo schermo 3D del telefono. Nessuna animazione di apertura del supporto.
- Vestibilita osservata in piedi; nessuna prova completa di posture prone, corsa, veicoli, server dedicato o multiplayer.
- I sei cataloghi sono verificati come risorse risolte; la prova del componente arsenale e stata eseguita soltanto sull'arsenale USA.
- Nessun collaudo completo della versione impugnabile in questa sessione.
- Il limite 32 punti e implementato; non e stato eseguito un test di saturazione. Punti locali al client, senza rete o salvataggio persistente.
- L'asserzione `Resources are leaking! Check log!` e ricomparsa durante Validate and Reload Scripts con il mondo aperto. Il log elenca risorse materiali fisici/terreno ancora referenziate. Non posso confermare la causa; non e dimostrato che dipenda dal telefono. Dopo Ignora, ricarica e ritorno al World Editor completati.

## Evidenze locali

Sessione principale: `local Workbench logs, not included\logs_2026-11-02_12-26-15` (cataloghi 12:35; arsenale 12:53; slot 13:19; mappa osservata nella UI 13:12-13:14 circa).

Sessione dopo riavvio corretto: `local Workbench logs, not included\logs_2026-11-02_16-50-10` (binding 16:59; componente/contesto 17:04; importazione texture/materiali 17:21; personaggio finale 17:30; evento input nativo 17:32).

L'avvio diretto richiede la cartella del gioco base come working directory e la directory Workshop delle dipendenze tramite `-addonsDir`. Lo script `Tools/Apri-Workbench-ATAK.ps1` e stato eseguito e ha aperto ATAK_TEST con RHS_Content_01, RHS_Content_02 e RHS_Core visibili. Riferimenti ufficiali: [parametri di avvio](https://community.bistudio.com/wiki/Arma_Reforger:Startup_Parameters), [risoluzione dipendenze](https://community.bistudio.com/wiki/Arma_Reforger:Resource_Manager:Options).


