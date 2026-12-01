# Pinout

I pin qui sotto sono trascritti dalle define presenti negli sketch. La numerazione è quella usata dal codice con `pinMode`/`analogRead`/`analogWrite`.

## Trasmettitore — `esp32c3_joystick_mapped` (ESP32-C3 SuperMini)

| Funzione | Pin |
| --- | --- |
| Joystick 1 asse X | GPIO 5 |
| Joystick 1 asse Y | GPIO 4 |
| Joystick 2 asse X | GPIO 7 |
| Joystick 2 asse Y | GPIO 6 |
| Pulsante 1 | GPIO 2 |
| Pulsante 2 | GPIO 1 |

I pulsanti sono letti con logica invertita (`!digitalRead`): sono considerati premuti quando il pin è LOW.

Gli assi sono configurati con `analogReadResolution(12)` e `ADC_11db`.

## Ricevitore ESP-NOW — `esp32_car_esp-now` (ESP32)

| Motore | Pin A | Pin B |
| --- | --- | --- |
| M1 | GPIO 23 | GPIO 27 |
| M2 | GPIO 19 | GPIO 18 |
| M3 | GPIO 32 | GPIO 33 |
| M4 | GPIO 25 | GPIO 26 |

## Ricevitore Bluetooth — `esp32_car_bluetooth` (ESP32)

| Motore | Pin A | Pin B |
| --- | --- | --- |
| M1 | GPIO 18 | GPIO 19 |
| M2 | GPIO 33 | GPIO 32 |
| M3 | GPIO 23 | GPIO 27 |
| M4 | GPIO 26 | GPIO 25 |

> I due ricevitori usano quindi mappature diverse: controlla quale sketch stai caricando prima di collegare i driver motori.

Per ciascun motore il codice scrive il valore assoluto della velocità su un pin e `0` sull'altro, in base al segno del comando ricevuto.
