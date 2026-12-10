# Sistema de Seguridad Doméstica con Arduino UNO

Prototipo de sistema de seguridad doméstica de bajo costo basado en **Arduino UNO**, diseñado para detectar intrusos e incendios/fugas de gas mediante cuatro sensores y responder con alertas sonoras, luminosas y monitoreo serial.

Proyecto desarrollado para el curso de **Arquitectura de Computadoras** — Universidad Nacional Tecnológica de Lima Sur (UNTELS).

---

## Características principales

* **Atención inmediata por interrupciones externas:** Uso de pines `D2` (`INT0`) y `D3` (`INT1`) para detectar movimiento y apertura de puertas sin esperar el ciclo de lectura periódica.
* **Conversión Analógico-Digital (ADC):** Lectura continua del nivel de humo o gas combustible a través de `A0`.
* **Medición ultrasónica filtrada:** Promedio de 3 lecturas en el sensor HC-SR04 para evitar falsas alarmas por ruido.
* **Priorización de alertas:** Si ocurren varios eventos simultáneos, el sistema prioriza: `HUMO` > `INTRUSO` > `CERCA` > `NORMAL`.
* **Monitoreo por puerto serie:** Envío de telemetría en formato CSV cada `500 ms` a `9600 baudios`.

---

## Componentes utilizados

* 1x Placa **Arduino UNO** (ATmega328P)
* 1x Sensor de movimiento **PIR HC-SR501**
* 1x Sensor ultrasónico **HC-SR04**
* 1x **Sensor magnético** de puerta (interruptor de láminas + imán)
* 1x Sensor de humo y gas **MQ-2**
* 1x **Buzzer** activo/pasivo
* 3x **LEDs** (verde, rojo y amarillo) + 3x resistencias de **220 Ω**
* Protoboard y cables jumper

---

## Asignación de pines (Arduino UNO)

| Componente | Pin Arduino | Modo / Observación |
| :--- | :---: | :--- |
| **PIR HC-SR501 (OUT)** | `D2` (`INT0`) | Interrupción externa (`RISING`) |
| **Sensor magnético** | `D3` (`INT1`) | Interrupción externa (`CHANGE`) con `INPUT_PULLUP` |
| **LED Verde** | `D5` | Salida digital (con resistencia de 220 Ω) |
| **LED Rojo** | `D6` | Salida digital (con resistencia de 220 Ω) |
| **LED Amarillo** | `D7` | Salida digital (con resistencia de 220 Ω) |
| **Buzzer (+)** | `D8` | Salida digital |
| **HC-SR04 (Trig)** | `D9` | Salida digital (disparo de pulso) |
| **HC-SR04 (Echo)** | `D10` | Entrada digital (lectura de eco) |
| **MQ-2 (AO)** | `A0` | Entrada analógica (0 – 1023) |

---

## Lógica de decisión y alertas

| Condición | Sensor | LED encendido | Patrón del Buzzer | Estado Serial |
| :--- | :--- | :--- | :--- | :--- |
| **Sin eventos** | Todos | Verde | Apagado | `NORMAL` |
| **Persona cerca (< 30 cm)** | HC-SR04 | Ninguno | Pitidos lentos (`400 ms`) | `CERCA` |
| **Movimiento o puerta abierta** | PIR / Magnético | Rojo | Pitidos rápidos (`100 ms`) | `INTRUSO` |
| **Humo o gas (> umbral)** | MQ-2 | Amarillo | Continuo | `HUMO` |

---

## Cómo ejecutar el proyecto

1. Descarga o clona este repositorio:
   ```bash
   git clone [https://github.com/paultorrin/sistema_seguridad_arduino_uno.git](https://github.com/paultorrin/sistema_seguridad_arduino_uno.git)
