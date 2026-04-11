# Clock generator with CH32V003J4M6

This is an alternative to the [ATtiny clock generator](https://github.com/fastjack/attiny-clockgen) I created some time ago.

This is supposed to be a cheaper version of the clock generator. The cheapest ATtiny25 is currently around 0.80 EUR (on Mouser). A CH32V003J4M6 is around 0.20 EUR (Digikey, Olimex)

## Connections
- PC1 (PIN 5) select between 50 Hz (HIGH) / 60 Hz (LOW)
- PA1 (PIN 1) clock signal output

## Calibration
By default the generated clock signal was a bit too fast (50.3 Hz). I added a HSI trim value (`src/main.c:11`) that can be adjusted. This value adjust the frequency of the internal high-frequency RC oscillator. In my case a value of 13 resulted in a output frequency of 50.08 Hz.
![Image of logic analyzer display](docs/logic-analyzer.png)

## Caveats
The CH32V003 runs at 3.3V. The PC1 input is 5V tolerant. But the PA1 output outputs only 3.3V. I am not sure the CIA will accept this as a valid TOD clock.

## Programming
Connect your WCH LinkE's SWDIO pin to PIN 8 (SWIO) of the ch32v003. 