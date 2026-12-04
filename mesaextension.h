/*
 * File:   mesaextension.h
 * Author: bub
 */

#ifndef MESAEXTENSION_H
#define MESAEXTENSION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

// Virtuelle Ports auf dem MESA-extension Board (basierend auf drei MCP23008)
typedef enum {
    MESAEXT_PORT_H = 0, // MCP23008_00
    MESAEXT_PORT_I,     // MCP23008_01
    MESAEXT_PORT_J,     // MCP23008_02
    MESAEXT_PORT_COUNT
} mesaext_port_t;

// Lesehilfen fuer input_mask (1 = Eingang, 0 = Ausgang)
#define MESAEXT_ALL_INPUTS   0xFFu
#define MESAEXT_ALL_OUTPUTS  0x00u
#define MESAEXT_PIN_INPUT(p)  (uint8_t)(1u << (p))

// Spezifische Pins auf Port J (MCP23008_02)
#define MESAEXT_PJ_LED_PJ4_PIN     4u // LED P2 / PJ4 (low-aktiv)
#define MESAEXT_PJ_LED_PJ5_PIN     5u // LED P3 / PJ5 (low-aktiv)
#define MESAEXT_PJ_DS3234_RST_PIN  6u // RTC nRST (Output, active low)
#define MESAEXT_PJ_DS3234_INT_PIN  7u // RTC nINT (Input, active low)

// Initialisiert einen virtuellen Port (Bit = 1 -> Eingang, Bit = 0 -> Ausgang)
bool MesaExt_InitPort(mesaext_port_t port, uint8_t input_mask);

// Initialisiert alle virtuellen Ports (Port J mit fester Hardware-Maske 0x8F)
bool MesaExt_InitAll(uint8_t port_h_input_mask, uint8_t port_i_input_mask, uint8_t port_j_input_mask);

// Byte- und Pin-Zugriffe auf virtuelle Ports
bool MesaExt_WritePort(mesaext_port_t port, uint8_t value);
bool MesaExt_ReadPort(mesaext_port_t port, uint8_t *value);
bool MesaExt_WritePin(mesaext_port_t port, uint8_t pin, bool level);
bool MesaExt_ReadPin(mesaext_port_t port, uint8_t pin, bool *level);

// Komfortfunktionen fuer die Spezialpins an Port J
bool MesaExt_SetLED_PJ4(bool turn_on);
bool MesaExt_SetLED_PJ5(bool turn_on);
bool MesaExt_SetDS3234Reset(bool active);
bool MesaExt_GetDS3234Interrupt(bool *level);

#ifdef __cplusplus
}
#endif

#endif /* MESAEXTENSION_H */