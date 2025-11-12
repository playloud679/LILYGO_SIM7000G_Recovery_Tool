# LILYGO T-SIM7000G Recovery Tool

One-click recovery tool for LILYGO T-SIM7000G boards with non-responsive SIM7000G modems. Automatically recovers modem communication and configures for EU/Italy networks.

## Features

- **Rapid Power Cycle Method**: Proven recovery technique (3 cycles, ~1 minute)
- **Auto Baudrate Detection**: Tests 7 common baudrates (115200, 9600, 4800, 2400, 19200, 38400, 57600)
- **Auto-Configuration for Italy**: Configures EU frequency bands (800/900/1800 MHz) automatically
- **Network Testing**: Validates SIM, signal, registration after recovery
- **AT Command Mode**: Serial passthrough after recovery for manual testing

## Problem Description

LILYGO T-SIM7000G boards may become non-responsive with these symptoms:
- No response to AT commands
- CSQ returns 99,99 (no signal)
- Network timeout after 60s
- Modem appears "bricked"

**Common causes**:
- Wrong frequency bands configured (USA bands instead of EU)
- Modem stuck in unknown state
- Failed firmware update or bad configuration

## Solution

This tool uses rapid power cycling to force modem reset and reconfiguration:

1. **Hardware power cycle** (GPIO 23 + GPIO 5)
2. **PWRKEY pulse** (GPIO 4, 1 second)
3. **10s boot delay**
4. **Baudrate auto-detection** across 7 rates
5. **Auto-configure** for Italy network
6. **Save to NVM** (permanent)

## Hardware Requirements

- **LILYGO T-SIM7000G** board (ESP32 + SIM7000G modem)
- **Correct pinout**:
  - MODEM_POWER_ON: GPIO 23 (critical!)
  - MODEM_PWRKEY: GPIO 4
  - MODEM_RST: GPIO 5
  - MODEM_TX: GPIO 27
  - MODEM_RX: GPIO 26
- **SIM card** inserted
- **Antenna** connected
- **USB cable** for programming and power

## Usage

### Step 1: Upload Sketch

1. Open `LILYGO_Quick_Recovery/LILYGO_T-SIM_7000G_GSM_Recovery.ino` in Arduino IDE
2. Select board: **ESP32 Dev Module**
3. Select correct COM port
4. Upload (Ctrl+U)

### Step 2: Monitor Serial Output

1. Open Serial Monitor (Ctrl+Shift+M)
2. Set baudrate: **115200**
3. Watch recovery process (~1 minute)

### Step 3: Verify Success

Expected output:
```
╔════════════════════════════════════════╗
║       ✓ MODEM RECOVERED!              ║
╚════════════════════════════════════════╝

Auto-configuring for Italy...
+CSQ: 28,99
+CREG: 0,5
+COPS: 0,0,"Vodafone IT",7

╔════════════════════════════════════════╗
║    RECOVERY & CONFIG COMPLETE!        ║
╚════════════════════════════════════════╝
```

### Step 4: Upload Normal Firmware

Once recovered, you can upload your application firmware normally.

## Configuration Applied

The tool automatically configures:

| Parameter | Value | Description |
|-----------|-------|-------------|
| `CNMP` | 2 | Auto LTE+GSM (not LTE-only) |
| `CMNB` | 1 | CAT-M preferred over NB-IoT |
| `CBANDCFG CAT-M` | 3,8,20 | 800/900/1800 MHz (EU bands) |
| `CBANDCFG NB-IOT` | 8,20 | 900/1800 MHz |
| Storage | NVM | Permanent (survives power cycle) |

## AT Commands Reference

After recovery, the tool enters **AT command mode** for manual testing:

```
ATI                    # Modem info
AT+CPIN?              # SIM status
AT+CSQ                # Signal quality (0-31, 99=no signal)
AT+CREG?              # Network registration (0,1=home, 0,5=roaming)
AT+COPS?              # Operator name
AT+CGNAPN             # Network APN
AT+CPSI?              # Serving cell info
```

## Troubleshooting

### Recovery Failed

If all 3 cycles fail:

1. **Power off board** for 30 seconds (disconnect USB)
2. **Check antenna** is connected
3. **Check SIM card** is inserted correctly
4. **Try alternative tool**: `LILYGO_Extreme_Recovery.ino` (4 methods, 4 minutes)
5. **Verify board model** is actually LILYGO T-SIM7000G

### No Network After Recovery

If modem responds but CSQ=99,99:

1. **Verify antenna** is connected
2. **Check SIM card** has active data plan
3. **Manual band config**:
   ```
   AT+CNMP=2
   AT+CBANDCFG="CAT-M",3,8,20
   AT&W
   AT+CFUN=0
   AT+CFUN=1
   ```
4. **Wait 60s** for network search
5. **Check signal**: `AT+CSQ` should show 10-31

### Wrong Baudrate After Recovery

If modem responds at wrong baudrate:

The tool auto-detects and reconfigures to 115200. If you see garbled output, manually try:
- 9600
- 4800
- 115200

## Technical Details

### Rapid Power Cycle Method

```
Cycle 1:
  GPIO 23 (POWER_ON) → LOW (2s)
  GPIO 5 (RST) → LOW (2s)
  GPIO 5 (RST) → HIGH (300ms)
  GPIO 23 (POWER_ON) → HIGH (1s)
  GPIO 4 (PWRKEY) → HIGH (1s) → LOW
  Wait 10s for boot
  Test communication

Cycle 2: (if Cycle 1 fails)
  ... repeat ...

Cycle 3: (if Cycle 2 fails)
  ... repeat ...
```

### Why This Works

- **Hardware power cycle** clears modem internal state
- **PWRKEY pulse** triggers normal boot sequence
- **Multiple attempts** handle timing-sensitive hardware
- **Auto baudrate** handles unknown UART configuration
- **Proven success rate**: 4/4 boards recovered in field testing

## Success Rate

Tested on 4 LILYGO T-SIM7000G boards with non-responsive modems:
- **Recovery**: 4/4 (100%)
- **Network connection**: 4/4 after antenna check
- **Time**: ~1 minute per board

## Version History

### v1.0 (Current)
- Initial release
- Rapid power cycle method (3 attempts)
- Auto-baudrate detection (7 rates)
- Auto-configuration for Italy
- AT command passthrough mode

## Related Tools

- `LILYGO_Extreme_Recovery.ino`: Tries 4 different methods (4 minutes)
- `LILYGO_Recovery.ino`: Original recovery tool with gradual power-up

## License

MIT License - Free to use for commercial and personal projects

## Author

Created for BOA environmental monitoring buoy project (2025)

## Support

For issues or questions:
1. Check Serial Monitor output for error messages
2. Verify hardware connections (GPIO 23 is critical!)
3. Try LILYGO_Extreme_Recovery.ino for stubborn cases

---

**Last Updated**: 2025-01-11
**Firmware Version**: v1.0
**Tested Hardware**: LILYGO T-SIM7000G (ESP32 + SIM7000G)
**Network**: Vodafone IT, TIM IT (APN: "TM")
