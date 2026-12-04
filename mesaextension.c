/*
 * File:   mesaextension.c
 * Author: bub
 */

#include "mesaextension.h"
#include "MCP23008.h"

static const mcp23008_id_t mesaext_port_map[MESAEXT_PORT_COUNT] = {
    [MESAEXT_PORT_H] = MCP23008_00,
    [MESAEXT_PORT_I] = MCP23008_01,
    [MESAEXT_PORT_J] = MCP23008_02
};

static bool MesaExt_IsValidPort(mesaext_port_t port) {
    if (port >= MESAEXT_PORT_COUNT) {
        return false;
    }
    return true;
}

static bool MesaExt_WriteActiveLowPin(mesaext_port_t port, uint8_t pin, bool active) {
    bool pin_level = true;
    if (active) {
        pin_level = false;
    }
    return MesaExt_WritePin(port, pin, pin_level);
}

bool MesaExt_InitPort(mesaext_port_t port, uint8_t input_mask) {
    if (!MesaExt_IsValidPort(port)) {
        return false;
    }

    uint8_t mask = input_mask;
    if (port == MESAEXT_PORT_J) {
        // Bei Port J sind default P0 bis P3 Ausgänge (0) und P4, P5, P6 Ausgaenge (0) und P7 Eingang (1) -> 0x80
        mask = MESAEXT_PIN_INPUT(MESAEXT_PJ_DS3234_INT_PIN);
    }

    return MCP23008_Init(mesaext_port_map[port], mask);
}

bool MesaExt_InitAll(uint8_t port_h_input_mask, uint8_t port_i_input_mask, uint8_t port_j_input_mask) {
    bool success = true;

    success &= MesaExt_InitPort(MESAEXT_PORT_H, port_h_input_mask);
    success &= MesaExt_InitPort(MESAEXT_PORT_I, port_i_input_mask);
    success &= MesaExt_InitPort(MESAEXT_PORT_J, port_j_input_mask);

    return success;
}

bool MesaExt_WritePort(mesaext_port_t port, uint8_t value) {
    if (!MesaExt_IsValidPort(port)) {
        return false;
    }

    return MCP23008_WriteByte(mesaext_port_map[port], value);
}

bool MesaExt_ReadPort(mesaext_port_t port, uint8_t *value) {
    if (!MesaExt_IsValidPort(port)) {
        return false;
    }

    return MCP23008_ReadByte(mesaext_port_map[port], value);
}

bool MesaExt_WritePin(mesaext_port_t port, uint8_t pin, bool level) {
    if (!MesaExt_IsValidPort(port)) {
        return false;
    }

    return MCP23008_WritePin(mesaext_port_map[port], pin, level);
}

bool MesaExt_ReadPin(mesaext_port_t port, uint8_t pin, bool *level) {
    if (!MesaExt_IsValidPort(port)) {
        return false;
    }

    return MCP23008_ReadPin(mesaext_port_map[port], pin, level);
}

// --- Komfortfunktionen fuer Port J ---

bool MesaExt_SetLED_PJ4(bool turn_on) {
    return MesaExt_WriteActiveLowPin(MESAEXT_PORT_J, MESAEXT_PJ_LED_PJ4_PIN, turn_on);
}

bool MesaExt_SetLED_PJ5(bool turn_on) {
    return MesaExt_WriteActiveLowPin(MESAEXT_PORT_J, MESAEXT_PJ_LED_PJ5_PIN, turn_on);
}

bool MesaExt_SetDS3234Reset(bool active) {
    return MesaExt_WriteActiveLowPin(MESAEXT_PORT_J, MESAEXT_PJ_DS3234_RST_PIN, active);
}

bool MesaExt_GetDS3234Interrupt(bool *level) {
    return MesaExt_ReadPin(MESAEXT_PORT_J, MESAEXT_PJ_DS3234_INT_PIN, level);
}