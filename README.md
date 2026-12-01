# Wireless-Controller

Un vecchio controller trasformato in un telecomando wireless per una vettura a 4 ruote mecanum, controllata da due ESP32.

Lo sketch del trasmettitore legge 4 assi joystick e 2 pulsanti, calcola la velocità dei 4 motori (cinematica mecanum in configurazione X) e invia i valori alla vettura tramite **ESP-NOW**. Lo sketch della vettura riceve il payload e comanda i driver dei motori, con un timeout di sicurezza che ferma tutto se il segnale si interrompe.

## Struttura del repository

| Cartella | Ruolo | Board |
| --- | --- | --- |
| [`esp32c3_joystick_mapped/`](esp32c3_joystick_mapped) | Trasmettitore: lettura joystick, calibrazione, calcolo motori, invio ESP-NOW | ESP32-C3 SuperMini |
| [`esp32_car_esp-now/`](esp32_car_esp-now) | Ricevitore ESP-NOW sulla vettura + pilotaggio dei 4 motori | ESP32 |
| [`esp32_car_bluetooth/`](esp32_car_bluetooth) | Variante Bluetooth Serial, riceve lo stesso payload dell'ESP-NOW | ESP32 |

Ogni cartella è uno sketch Arduino autonomo: il nome della cartella coincide con il nome del file `.ino`, come richiesto dall'IDE di Arduino. Il codice sorgente non è stato modificato.

## Documentazione

- [Guida all'uso](docs/GUIDA.md) — installazione, librerie, caricamento, calibrazione e problemi comuni
- [Pinout](docs/PINOUT.md) — mappa dei pin del trasmettitore e dei due ricevitori
- [Protocollo di comunicazione](docs/PROTOCOLLO.md) — formato del payload, cinematica mecanum, valori e timeout

## Avvio rapido

1. Installa l'IDE di Arduino e, da **Gestione schede**, il core `esp32` di Espressif Systems.
2. Installa la libreria **ESP32_NOW** (serve sia al trasmettitore sia al ricevitore ESP-NOW).
3. Carica `esp32_car_esp-now` sulla vettura e leggi il suo MAC address sul monitor seriale.
4. Carica `esp32c3_joystick_mapped` sul telecomando, verificando che il MAC del ricevitore nel codice corrisponda a quello stampato dalla vettura.
5. Alimenta entrambi: il trasmettitore esegue la calibrazione dei joystick al boot, poi inizia a inviare i comandi ogni 100 ms.

> I dettagli e le avvertenze sono nella [guida all'uso](docs/GUIDA.md).
