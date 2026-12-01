# Protocollo di comunicazione

## Trasporto

- **Tecnologia**: ESP-NOW, senza encryption (`peer.encrypt = false`), canale `0`.
- **Direzione**: trasmettitore → vettura, un pacchetto ogni **100 ms**.
- La variante Bluetooth (`esp32_car_bluetooth`) usa lo stesso payload binario, trasmesso però sulla seriale Bluetooth con nome `Esp32-CAR1`.
- **Indirizzo destinatario**: impostato nel trasmettitore con `receiverMac`; deve coincidere con il MAC stampato dal ricevitore all'avvio.

## Payload

Vengono inviati 4 valori interi con segno da 16 bit, in una struttura `Payload`:

| Campo | Tipo | Intervallo | Significato |
| --- | --- | --- | --- |
| `M1` | `int16_t` | -255 … +255 | velocità motore 1 |
| `M2` | `int16_t` | -255 … +255 | velocità motore 2 |
| `M3` | `int16_t` | -255 … +255 | velocità motore 3 |
| `M4` | `int16_t` | -255 … +255 | velocità motore 4 |

Il segno indica la direzione di rotazione; `0` significa motore fermo.

## Dal joystick ai motori

Il trasmettitore costruisce tre comandi dagli assi:

- **avanti/indietro** dall'asse Y del joystick 1 (invertito),
- **rotazione** dall'asse X del joystick 2,
- **spostamento laterale (slide)** dall'asse Y del joystick 2 (invertito).

La cinetica mecanum in configurazione X è:

```
M1 = avantiIndietro + rotazione + slide
M2 = avantiIndietro - rotazione - slide
M3 = avantiIndietro - rotazione + slide
M4 = avantiIndietro + rotazione - slide
```

I pulsanti 1 e 2 aggiungono uno spinta di **+200/-200** ai motori M3 e M4 (drift a destra/sinistra). Se uno o più valori superano 255, tutti i comandi vengono riscalati proporzionalmente per mantenere i rapporti tra i motori.

Prima della conversione, ogni asse ADC viene mappato separatamente rispetto al centro calibrato: `0 → centro` diventa `-255 → 0`, `centro → 4095` diventa `0 → +255`. I valori compresi in `-10 … +10` vengono azzerati dalla zona morta.

## Timeout di sicurezza

Il ricevitore aggiorna `ultimoPacchetto` a ogni pacchetto ricevuto. Se in **500 ms** non arriva nulla, imposta `M1..M4 = 0`, fermando la vettura. Il controllo è nella funzione `loop()` dello sketch ricevitore.
