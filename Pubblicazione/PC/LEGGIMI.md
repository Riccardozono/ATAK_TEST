# ATAK_TEST per Arma Reforger · 13 dicembre 2026

**Candidato locale PC. Attendere la disponibilità sul Workshop prima di modificare game.mods.** Il 13 dicembre il servizio ha risposto «Addon was not found on workshop» per `6ABEEE8A11ADA200`. Inserirlo adesso in una configurazione attiva può impedirne l'avvio.

## Contenuto

- `addons/ATAK_TEST` contiene i tre file prodotti dal Workbench 1.9.0.42. È un pacchetto locale. Il Workshop genera i propri file durante la pubblicazione.
- `game.mods.json` contiene esclusivamente le quattro voci per l'array esistente. Nessun indirizzo di rete, scenario, amministratore o servizio viene configurato.
- `Verifica-ATAK.ps1` legge gli hash locali. Se si specifica `-Configurazione` controlla anche gli ID e i duplicati nel file esistente, senza scriverlo o avviare programmi di gioco. Non verifica la disponibilità online né l'intero schema.
- La scheda Workshop e il progetto sorgente sono separati da questo pacchetto. Non distribuire i sorgenti ai giocatori.

## Prima della pubblicazione

1. Confermare i diritti di distribuzione della base del telefono e delle sue texture derivate dal progetto locale IMPER_TECHNOLOGIES. Non è stato possibile verificarli. Stabilire la licenza con il titolare. Non è stata selezionata alcuna licenza.
2. Estrarre la copia pulita del progetto in una cartella separata dal progetto di sviluppo. Aprire solo una copia di ATAK_TEST per volta nel Workbench, hanno lo stesso GUID. Servono i tre pacchetti RHS indicati sotto. Verificare che non siano presenti la demo o i log e che il progetto mantenga il GUID.
3. Per l'uso da parte dei giocatori, Bohemia consente la visibilità **Unlisted**. Chi ha accesso al contenuto potrà scaricarlo. **Private** ne limita l'accesso all'autore. Usare una directory di pubblicazione esterna al progetto. Il numero di versione è una proposta e deve corrispondere alla versione effettivamente pubblicata.
4. Verificare con un secondo account autorizzato la possibilità di scaricare la revisione e le dipendenze. Confrontare ID e versione con il JSON esportato dal mod manager. Se non coincidono, fermare l'integrazione.

## Integrazione su un server esistente

Conservare una copia della configurazione e delle revisioni funzionanti. Dopo la pubblicazione, integrare nel campo `game.mods` solo le voci mancanti del frammento, senza rimpiazzare le altre mod. Conservare scenario, parametri, permessi e ordine delle voci esistenti. RHS Content Pack 01, Content Pack 02 e Status Quo risultavano tutti alla versione 0.17.5281 nell'installazione esaminata. Le versioni sono omesse dal frammento per evitare di imporre una revisione ormai superata. Per fissarle usare soltanto revisioni scaricabili già convalidate insieme. Non serve IMPER_TECHNOLOGIES.

Da PowerShell 7, nella cartella estratta, il controllo dei file è `./Verifica-ATAK.ps1`. Per leggere anche una copia della configurazione usare `./Verifica-ATAK.ps1 -Configurazione "percorso-del-file.json"`. Se l'esecuzione di script è bloccata, verificare gli hash dei tre file con `Get-FileHash .\addons\ATAK_TEST\* -Algorithm SHA256` e confrontarli con SHA256SUMS.txt. Non cambiare le regole del sistema.

## Criteri di accettazione

Sul server esistente, durante una finestra di manutenzione autorizzata, verificare il caricamento effettivo di ATAKTEST, RHS_Core e dei due pacchetti. Prima dell'uso generale verificare con due client su Arland l'accesso con download pulito, la presenza dei due oggetti in Equipaggiamento, l'aggancio e lo sgancio JPC, il passaggio a un secondo giocatore, la riapertura dopo morte e riconnessione, l'indipendenza dei marker e il ritorno alla mappa ordinaria. Verificare separatamente il giubbotto senza slot patch. Queste prove tra giocatori restano aperte.

In caso di errore di avvio o impossibilità di accesso, ripristinare la configurazione e le revisioni precedenti con il gestore del server. Non eliminare le dipendenze RHS già usate da altre mod. Il frammento non avvia né modifica un server.

## Riferimenti

- [Bohemia Interactive, pubblicazione](https://community.bistudio.com/wiki/Arma_Reforger%3AMod_Publishing_Process)
- [Bohemia Interactive, configurazione](https://community.bistudio.com/wiki/Arma_Reforger%3AServer_Config)

