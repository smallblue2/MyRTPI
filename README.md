# MyRTPI (Real Time Passenger Info)

This project is a container microservice paired with ESP32 software for the sign. This makes use of [GTFS-Realtime](https://gtfs.org/) to display your own custom [Real Time Passenger Info](https://ipi.ie/sites/default/files/thesis_bryan_sweeney.pdf#:~:text=Initially%20Dublin%20Bus%20were%20to%20have%20complete,the%20introduction%20of%20Real%20Time%20Passenger%20Information'.) sign.

This is specifically designed for an ESP32 E-Paper HMI Display, with the specific model I'm using being [Elecrow's 4.2" ESP32 E-paper HMI Display](https://www.elecrow.com/crowpanel-esp32-4-2-e-paper-hmi-display-with-400-300-resolution-black-white-color-driven-by-spi-interface.html).

The purposes of this project are to familiarise myself with some ESP32 embedded programming (hence the `./board/demo` folder), and to turn my ESP32 E-Ink display into a customised RTPI sign.
