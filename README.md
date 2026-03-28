# Peristaltic Pump Dispenser
Simple liquid dispenser built with a custom PCB and enclosure. Uses USB-C for power and a programmable nRF52832 connected to four motor drivers.

![assembly side](./static/3d_model_side.png)
![assembly top](./static/3d_model_top.png)

![pcb top](./static/pcb_side.png)
![pcb top](./static/pcb_top.png)

## Features
- CH224K for USB-C PD; manually selectable voltages: 5V/9V/12V (15V questional, please don't do 15)
    - a poor little 3.3V linear voltage regulator :(
- External I2C temperature sensor SHT40
- 4 motor drivers DRV8837
- Programmable microcontroller nRF52832 using SWD
- Kamoer peristaltic pump

## PCB
![Schematics](./pcb/outputs/svgs/motor_driver.svg)

![PCB](./pcb/outputs/svgs/pcb.svg)

## Enclosure
https://cad.onshape.com/documents/7e20a9fdce0eee87ba2d075a/w/15cfd0bb4a3feb946190849f/e/78fde839bef88b340e999bef

## TODO
- Spend more time on 3d model
    - 3D model wires
    - Change colors
