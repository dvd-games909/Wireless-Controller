# Guida all'uso

## 1. Preparazione dell'ambiente

- **IDE**: Arduino IDE 2.x (va bene anche la versione 1.8, ma si consiglia la 2.x).
- **Core**: apri *Strumenti → Gestione schede…*, cerca `esp32` e installa il pacchetto **esp32** di *Espressif Systems*.
- **Librerie** (*Strumenti → Gestione librerie…*):
  - `ESP32_NOW` — necessaria per `esp32c3_joystick_mapped` e `esp32_car_esp-now`.
  - `BluetoothSerial` — inclusa nel core ESP32, serve solo a `esp32_car_bluetooth`.

## 2. Caricamento degli sketch

Apri direttamente la cartella dello sketch desiderata: l'IDE riconosce il file `.ino` perché la cartella ha lo stesso nome.

| Sketch | Scheda da selezionare | Note |
| --- | --- | --- |
| `esp32c3_joystick_mapped` | **ESP32C3 Dev Module** (o la board C3 corrispondente) | Trasmettitore, va sul telecomando |
| `esp32_car_esp-now` | **ESP32 Dev Module** | Ricevitore, va sulla vettura |
| `esp32_car_bluetooth` | **ESP32 Dev Module** | Solo sperimentazione |

Dopo il caricamento, apri il **Monitor Seriale** a **115200 baud** per vedere i valori.

## 3. Abbinamento trasmettitore ↔ vettura

Il ricevitore ESP-NOW stampa il proprio MAC address all'avvio:

```
MAC Address: 30:AE:A4:0D:BA:D8
```

Il trasmettitore ha questo indirizzo impostato come destinatario (`receiverMac`). Se la tua vettura ha un MAC diverso, **devi aggiornare quella costante nello sketch del trasmettitore** prima di caricarlo, altrimenti i pacchetti non arrivano.

Entrambi i dispositivi devono essere nella stessa rete Wi-Fi locale: il codice imposta `WiFi.mode(WIFI_STA)` su entrambi e non usa `encrypt`.

## 4. Calibrazione dei joystick

All'alimentazione del trasmettitore parte la calibrazione: vengono letti 100 campioni per ciascun asse con i joystick a riposo.

- Non toccare i joystick per circa 2 secondi.
- Sul monitor seriale compaiono i centri calibrati e poi `Calibrazione completata`.
- Se la calibrazione avviene con un joystick inclinato, il centro sarà sbagliato: riavvia il dispositivo tenendo tutto fermo.

La lettura ADC usa 12 bit (0–4095), 16 campioni in media per asse e una zona morta di 10 unità sul valore mapped -255/+255.

## 5. Verifica del funzionamento

- Sul trasmettitore il monitor seriale mostra `J1X, J1Y, J2X, J2Y, BUT1, BUT2` e subito dopo `M1..M4`: sono i comandi calcolati e inviati.
- Sulla vettura il monitor seriale mostra i quattro valori ricevuti `M1 M2 M3 M4`.
- Se per oltre 500 ms non arriva alcun pacchetto, i valori vengono azzerati e i motori si fermano.

## 6. Problemi comuni

| Sintomo | Causa probabile | Soluzione |
| --- | --- | --- |
| La vettura non riceve nulla | MAC del ricevitore diverso da quello impostato | Aggiorna `receiverMac` nel trasmettitore |
| Compilazione fallita su `ESP32_NOW.h` | Libreria mancante o versione non compatibile | Installa/aggiorna `ESP32_NOW` |
| Valori dei joystick sempre compressi su un lato | Calibrazione fatta con joystick mosso | Riavvia senza toccare i comandi |
| I motori non si fermano | Nessun pacchetto ricevuto e timeout non attivo | Controlla alimentazione e MAC; il timeout è di 500 ms |

## 7. Nota sullo sketch Bluetooth

`esp32_car_bluetooth` è la variante in via di sviluppo: espone il dispositivo con il nome `Esp32-CAR1` e riceve gli stessi **8 byte binari** del payload ESP-NOW (4 × `int16_t`: M1, M2, M3, M4).

La funzione `MSG()` viene richiamata all'inizio del `loop()`: quando arrivano almeno 8 byte, li copia in `datiRicevuti` e aggiorna `ultimoPacchetto`, così il timeout di 500 ms resta attivo anche in questa versione.

L'app o il dispositivo che invia i comandi deve trasmettere il payload come 8 byte binari, nello stesso formato usato dal trasmettitore, non come testo. I pin dei motori di questa variante sono diversi da quelli dello sketch ESP-NOW: vedi [PINOUT.md](PINOUT.md).
