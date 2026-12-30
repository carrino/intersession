# Datasheets and board references

Everything on the CLUE and everything in the parts order, in one place. The I2C address
is the one the day 1 sketch looks for. Each file links back to where it came from, so a
newer revision can be fetched from the same place.

## The CLUE board

From Adafruit's [CLUE PCB repository](https://github.com/adafruit/Adafruit-CLUE-PCB) and
[learn guide](https://learn.adafruit.com/adafruit-clue/downloads), shared by Adafruit
under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).

| File | What it shows |
| --- | --- |
| [CLUE_schematic.png](clue/CLUE_schematic.png) | Full schematic, rev D, at full resolution: zoom in. |
| [CLUE_pinout.svg](clue/CLUE_pinout.svg), [CLUE_pinout.pdf](clue/CLUE_pinout.pdf) | Every pin with its Arduino number, nRF52840 port and what it is wired to. |
| [CLUE_fab_print.png](clue/CLUE_fab_print.png) | Board outline and dimensions. |

The processor's own documents are large, so they are links rather than copies: the
[nRF52840 product specification](https://cdn-learn.adafruit.com/assets/assets/000/068/543/original/nRF52840_PS_v1.0.pdf)
and the [Raytac MDBT50Q module](https://cdn-learn.adafruit.com/assets/assets/000/068/544/original/Raytac_MDBT50Q.pdf)
it sits in.

## The board, front and back

| Front | Back |
| --- | --- |
| [![The front of the CLUE: the screen, with a button either side](https://cdn-learn.adafruit.com/assets/assets/000/087/846/medium800/adafruit_products_Clue_top.jpg)](https://cdn-learn.adafruit.com/assets/assets/000/087/846/large1024/adafruit_products_Clue_top.jpg) | [![The back of the CLUE, where the parts are](https://cdn-learn.adafruit.com/assets/assets/000/087/848/medium800/adafruit_products_Clue_pinouts.png)](https://cdn-learn.adafruit.com/assets/assets/000/087/848/large1024/adafruit_products_Clue_pinouts.png) |

Adafruit's photos, from its [CLUE guide](https://learn.adafruit.com/adafruit-clue/pinouts)
and shown here from Adafruit's site; click one for a larger copy. That guide has a photo
for each part with the part outlined. The board in the photos is from 2020: newer boards
have a different motion chip, as the next table says.

**On the front**

- The screen, with button A to its left and button B to its right.
- Above the screen, the light, gesture and proximity sensor (APDS-9960): the dark window
  between the two white LEDs.
- Along the bottom, the five big pads 0, 1, 2, 3V and GND, for alligator clips, and the
  gold fingers of the edge connector between them. Pads 0, 1 and 2 are the touch pads.

**On the back**, by what is printed on the board next to each part:

| Printed on the board | What it is | Where in the photo |
| --- | --- | --- |
| nRF52840 BLE | The processor and its Bluetooth radio, under the metal can; the blue end is the antenna | Top left |
| STEMMA | The STEMMA QT port, where plug-in boards join the I2C bus | Top, left of the USB socket |
| (nothing) | Micro USB socket: power, and uploading programs | Top middle |
| LED | The small red LED | Right of the USB socket |
| RESET | The reset button; press it twice quickly for the bootloader | Top, right of the LED |
| 3-6V BATTERY | The battery plug | Top right |
| NEOPIXEL | The color LED | The white square under the USB socket |
| (nothing) | The 2 MB flash chip (QSPI), marked 25Q16 | The eight-legged chip under STEMMA |
| TEMP + PRESSURE | Pressure and temperature sensor (BMP280) | The small silver can with a hole, below the flash chip |
| HUMIDITY | Humidity and temperature sensor (SHT30) | The black chip right of the silver can |
| GYRO + ACCEL | The motion sensor | The black chip right of that, by the X, Y and Z arrows |
| MIC | The microphone | The gold can at the left |
| MAG | The magnetometer (LIS3MDL) | The small black chip under the microphone |
| 1.3" TFT | Where the screen's ribbon cable plugs in | The white connector and orange cable, right of middle |
| (nothing) | The speaker | The black square at the lower right |
| GND, 3V, #2, #1, #0 | The five big pads again, in the opposite order seen from behind | Along the bottom |

The X, Y and Z arrows printed beside the motion sensor are the directions its readings
are measured along.

## Sensors on the CLUE

| Part | What it measures | I2C | File | Source |
| --- | --- | --- | --- | --- |
| LSM6DS3TR-C | Accelerometer and gyro, CLUE v2 boards (from January 2025) | 0x6A | [LSM6DS3TR-C.pdf](LSM6DS3TR-C.pdf) | [Adafruit](https://cdn-shop.adafruit.com/product-files/4503/4503_LSM6DS3TR-C_datasheet.pdf) |
| LSM6DS33 | Accelerometer and gyro, earlier boards | 0x6A | [LSM6DS33.pdf](LSM6DS33.pdf) | [Pololu](https://www.pololu.com/file/0J1087/LSM6DS33.pdf) |
| LIS3MDL | Magnetometer | 0x1C | [LIS3MDL.pdf](LIS3MDL.pdf) | [Pololu](https://www.pololu.com/file/0J1089/LIS3MDL.pdf) |
| APDS-9960 | Color, light, proximity and gesture | 0x39 | [APDS-9960.pdf](APDS-9960.pdf) | [SparkFun](https://cdn.sparkfun.com/assets/learn_tutorials/3/2/1/Avago-APDS-9960-datasheet.pdf) |
| SHT30 | Humidity and temperature (the SHT3x family) | 0x44 | [SHT3x.pdf](SHT3x.pdf) | [Sensirion](https://sensirion.com/media/documents/213E6A3B/63A5A569/Datasheet_SHT3x_DIS.pdf) |
| BMP280 | Air pressure and temperature | 0x77 | [BMP280.pdf](BMP280.pdf) | [Bosch](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmp280-ds001.pdf) |
| MP34DT01-M | PDM microphone | not I2C | [MP34DT01-M.pdf](MP34DT01-M.pdf) | [Adafruit](https://cdn-learn.adafruit.com/assets/assets/000/049/977/original/MP34DT01-M.pdf) |

## STEMMA QT plug-ins in the parts order

| Part | What it is | I2C | File | Source |
| --- | --- | --- | --- | --- |
| VL53L4CX | Time-of-flight distance, 18° beam: indoors about 4 m off a light wall and 2 m off a dark one, 1 to 1.5 m in daylight | 0x29 | [VL53L4CX.pdf](VL53L4CX.pdf) | [Adafruit](https://cdn-learn.adafruit.com/assets/assets/000/111/219/original/vl53l4cx.pdf) |
| AMG8833 | 8x8 thermal camera (Panasonic Grid-EYE), 0 to 80 °C within 2.5 °C | 0x69, or 0x68 with its address pads bridged | [AMG8833.pdf](AMG8833.pdf) | [Adafruit](https://cdn-learn.adafruit.com/assets/assets/000/043/261/original/Grid-EYE_SPECIFICATIONS%28Reference%29.pdf) |
| MPR121 | 12 capacitive touch inputs | 0x5A | [MPR121.pdf](MPR121.pdf) | [NXP](https://www.nxp.com/docs/en/data-sheet/MPR121.pdf) |
| DRV2605L | Haptic motor driver | 0x5A | [DRV2605L.pdf](DRV2605L.pdf) | [TI](https://www.ti.com/lit/ds/symlink/drv2605l.pdf) |
| Vibrating mini motor disc | The motor the DRV2605L drives (datasheet in Chinese) | none | [vibration_motor_disc.pdf](vibration_motor_disc.pdf) | [Adafruit](https://cdn-shop.adafruit.com/product-files/1201/P1012_datasheet.pdf) |
| ANO encoder adapter | Dial, five buttons, through Adafruit's seesaw firmware | 0x49 | [ANO_encoder.jpg](ANO_encoder.jpg) (the encoder's drawing) | [Adafruit](https://cdn-shop.adafruit.com/product-files/5001/ANO+Encoder.jpg), [seesaw library](https://github.com/adafruit/Adafruit_Seesaw) |
| PA1010D | GPS | 0x10 | [PA1010D.pdf](PA1010D.pdf) | [Adafruit](https://cdn-learn.adafruit.com/assets/assets/000/084/295/original/CD_PA1010D_Datasheet_v.03.pdf) |
| SCD-43 | CO2, temperature and humidity (the SCD4x family) | 0x62 | [SCD4x.pdf](SCD4x.pdf) | [Sensirion](https://sensirion.com/media/documents/48C4B7FB/64C134E7/Sensirion_SCD4x_Datasheet.pdf) |
| MLX90632 | Non-contact temperature | 0x3A | [MLX90632.pdf](MLX90632.pdf) | [Melexis](https://www.melexis.com/-/media/files/documents/datasheets/mlx90632-datasheet-melexis.pdf) |
| LTR-390UV | UV and ambient light | 0x53 | [LTR-390UV.pdf](LTR-390UV.pdf) | [Lite-On](https://optoelectronics.liteon.com/upload/download/DS86-2015-0004/LTR-390UV_Final_%20DS_V1%201.pdf) |

## LED parts in the order

| Part | What it is | I2C | File | Source |
| --- | --- | --- | --- | --- |
| NeoPixel rings (16 and 12) | WS2812B color LEDs, one wire, 800 kHz | none | [WS2812B.pdf](WS2812B.pdf) | [Adafruit](https://cdn-shop.adafruit.com/datasheets/WS2812B.pdf) |
| NeoPixel stick, RGBW | SK6812 RGBW LEDs: the same protocol with a white byte | none | [SK6812RGBW.pdf](SK6812RGBW.pdf) | [Adafruit](https://cdn-shop.adafruit.com/product-files/2757/p2757_SK6812RGBW_REV01.pdf) |
| NeoDriver | An ATtiny1616 running seesaw that drives up to 512 NeoPixels, with 5 V data | 0x60 to 0x67 | the [guide](https://learn.adafruit.com/adafruit-neodriver-i2c-to-neopixel-driver) | |
| IS31FL3741 | 13×9 RGB LED matrix driver | 0x30 to 0x33 | [IS31FL3741.pdf](IS31FL3741.pdf) | [Adafruit](https://cdn-learn.adafruit.com/assets/assets/000/104/653/original/IS31FL3741.pdf) |

The MPR121 and DRV2605L share address 0x5A, so a project with both moves the MPR121 to
0x5B with its ADDR jumper. Two NeoDrivers on one CLUE need one moved off 0x60 by cutting an
address trace.

The datasheets are their manufacturers' documents, copied here for reference.
