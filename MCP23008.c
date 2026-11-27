/*
 * File:   MCP23008.c
 * Author: bub
 */

#include "mcc_generated_files/system/system.h"
#include "MCP23008.h"

extern bool TWI1_Write(uint16_t address, uint8_t *data, size_t dataLength);
extern bool TWI1_Read(uint16_t address, uint8_t *data, size_t dataLength);
extern bool TWI1_IsBusy(void);

// Register-Adressen des MCP23008
#define MCP23008_IODIR   0x00u
#define MCP23008_IPOL    0x01u
#define MCP23008_GPINTEN 0x02u
#define MCP23008_DEFVAL  0x03u
#define MCP23008_INTCON  0x04u
#define MCP23008_IOCON   0x05u
#define MCP23008_GPPU    0x06u
#define MCP23008_INTF    0x07u
#define MCP23008_INTCAP  0x08u
#define MCP23008_GPIO    0x09u
#define MCP23008_OLAT    0x0Au

#define MCP23008_TWI_TIMEOUT 1000u

static const uint8_t mcp23008_addresses[MCP23008_NUM_DEVICES] = {
    [MCP23008_PF] = MCP23008_PF_ADDR,
    [MCP23008_PG] = MCP23008_PG_ADDR,
    [MCP23008_PH] = MCP23008_PH_ADDR
};

// Shadow-Register fuer den aktuellen Ausgangszustand (1 = High, 0 = Low)
static uint8_t shadow_registers[MCP23008_NUM_DEVICES] = {
    [MCP23008_PF] = 0xFFu,
    [MCP23008_PG] = 0xFFu,
    [MCP23008_PH] = 0xFFu
};

static bool MCP23008_IsValidId(mcp23008_id_t id) {
    if (id >= MCP23008_NUM_DEVICES) {
        return false;
    }
    return true;
}

static bool MCP23008_WaitTwiIdle(void) {
    uint16_t timeout = MCP23008_TWI_TIMEOUT;
    while (TWI1_IsBusy()) {
        timeout--;
        if (timeout == 0u) {
            return false;
        }
    }
    return true;
}

static bool MCP23008_WriteRegister(uint8_t i2c_addr, uint8_t reg_addr, uint8_t data) {
    if (!MCP23008_WaitTwiIdle()) {
        return false;
    }

    uint8_t buffer[2];
    buffer[0] = reg_addr;
    buffer[1] = data;

    if (!TWI1_Write(i2c_addr, buffer, sizeof(buffer))) {
        return false;
    }

    return MCP23008_WaitTwiIdle();
}

static bool MCP23008_ReadRegister(uint8_t i2c_addr, uint8_t reg_addr, uint8_t *data) {
    if (data == NULL) {
        return false;
    }

    if (!MCP23008_WaitTwiIdle()) {
        return false;
    }

    uint8_t reg = reg_addr;
    if (!TWI1_Write(i2c_addr, &reg, 1u)) {
        return false;
    }

    if (!MCP23008_WaitTwiIdle()) {
        return false;
    }

    uint8_t rx = 0u;
    if (!TWI1_Read(i2c_addr, &rx, 1u)) {
        return false;
    }

    if (!MCP23008_WaitTwiIdle()) {
        return false;
    }

    *data = rx;
    return true;
}

/**
 * @brief Initialisiert einen MCP23008-Portexpander.
 * @param id            IC-Index (MCP23008_PF, MCP23008_PG, MCP23008_PH)
 * @param pindirection  1 = Eingang, 0 = Ausgang
 */
bool MCP23008_Init(mcp23008_id_t id, uint8_t pindirection) {
    if (!MCP23008_IsValidId(id)) {
        return false;
    }

    uint8_t addr = mcp23008_addresses[id];
    bool success = true;

    success &= MCP23008_WriteRegister(addr, MCP23008_IODIR, pindirection);
    success &= MCP23008_WriteRegister(addr, MCP23008_IPOL, 0x00u);
    success &= MCP23008_WriteRegister(addr, MCP23008_GPINTEN, 0x00u);
    success &= MCP23008_WriteRegister(addr, MCP23008_GPPU, 0x00u);
    success &= MCP23008_WriteRegister(addr, MCP23008_GPIO, shadow_registers[id]);

    return success;
}

bool MCP23008_WriteByte(mcp23008_id_t id, uint8_t value) {
    if (!MCP23008_IsValidId(id)) {
        return false;
    }

    shadow_registers[id] = value;
    return MCP23008_WriteRegister(mcp23008_addresses[id], MCP23008_GPIO, shadow_registers[id]);
}

bool MCP23008_ReadByte(mcp23008_id_t id, uint8_t *value) {
    if (!MCP23008_IsValidId(id) || value == NULL) {
        return false;
    }

    return MCP23008_ReadRegister(mcp23008_addresses[id], MCP23008_GPIO, value);
}

bool MCP23008_WritePin(mcp23008_id_t id, uint8_t pin, bool level) {
    if (!MCP23008_IsValidId(id) || pin > 7u) {
        return false;
    }

    uint8_t mask = (uint8_t)(1u << pin);
    if (level) {
        shadow_registers[id] |= mask;
    } else {
        shadow_registers[id] &= (uint8_t)~mask;
    }

    return MCP23008_WriteRegister(mcp23008_addresses[id], MCP23008_GPIO, shadow_registers[id]);
}

bool MCP23008_ReadPin(mcp23008_id_t id, uint8_t pin, bool *level) {
    if (!MCP23008_IsValidId(id) || pin > 7u || level == NULL) {
        return false;
    }

    uint8_t port_state = 0u;
    if (!MCP23008_ReadByte(id, &port_state)) {
        return false;
    }

    if ((port_state & (uint8_t)(1u << pin)) != 0u) {
        *level = true;
    } else {
        *level = false;
    }

    return true;
}

// --- Komfortfunktionen fuer K5 (MCP23008_PH) ---

bool MCP23008_PH_SetLED_PH4(bool turnOn) {
    return MCP23008_WritePin(MCP23008_PH, PH_LED_PH4_PIN, !turnOn);
}

bool MCP23008_PH_SetLED_PH5(bool turnOn) {
    return MCP23008_WritePin(MCP23008_PH, PH_LED_PH5_PIN, !turnOn);
}

bool MCP23008_PH_SetDS3234Reset(bool active) {
    return MCP23008_WritePin(MCP23008_PH, PH_DS3234_RST_PIN, !active);
}

bool MCP23008_PH_GetDS3234Interrupt(bool *level) {
    return MCP23008_ReadPin(MCP23008_PH, PH_DS3234_INT_PIN, level);
}