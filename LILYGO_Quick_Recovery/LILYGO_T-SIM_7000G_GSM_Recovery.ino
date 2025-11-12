/**
 * LILYGO T-SIM7000G QUICK RECOVERY
 *
 * Versione veloce - usa direttamente il metodo che funziona (rapid power cycles)
 * Tempo: ~1 minuto invece di 4
 *
 * UTILIZZO:
 * 1. Carica questo sketch
 * 2. Aspetta ~1 minuto
 * 3. Se vede "MODEM RECOVERED" → usa AT commands o ricarica firmware normale
 */

#define MODEM_PWRKEY      4
#define MODEM_POWER_ON   23
#define MODEM_TX         27
#define MODEM_RX         26
#define MODEM_RST         5

#define SerialMon Serial
#define SerialAT  Serial1

bool testModemCommunication() {
    uint32_t rates[] = {115200, 9600, 4800, 2400, 19200, 38400, 57600};

    for (int i = 0; i < 7; i++) {
        uint32_t rate = rates[i];
        Serial.printf("  Testing %u baud... ", rate);

        SerialAT.updateBaudRate(rate);
        delay(200);

        // Clear buffer
        while (SerialAT.available()) SerialAT.read();

        // Try AT command
        for (int attempt = 0; attempt < 3; attempt++) {
            SerialAT.println("AT");
            delay(300);

            String response = "";
            unsigned long start = millis();
            while (millis() - start < 500) {
                if (SerialAT.available()) {
                    response += (char)SerialAT.read();
                }
            }

            if (response.indexOf("OK") >= 0) {
                Serial.printf("✓ FOUND!\n");

                // Reconfigure to 115200 if needed
                if (rate != 115200) {
                    Serial.println("  Reconfiguring to 115200...");
                    SerialAT.println("AT+IPR=115200");
                    delay(500);
                    while (SerialAT.available()) SerialAT.read();

                    SerialAT.updateBaudRate(115200);
                    delay(500);

                    SerialAT.println("AT");
                    delay(200);
                    String test = SerialAT.readString();
                    if (test.indexOf("OK") >= 0) {
                        Serial.println("  ✓ Baudrate set to 115200");
                    }
                }
                return true;
            }
        }
        Serial.println("no response");
    }

    return false;
}

void rapidPowerCycles() {
    Serial.println("\n╔════════════════════════════════════════╗");
    Serial.println("║   RAPID POWER CYCLES RECOVERY         ║");
    Serial.println("╚════════════════════════════════════════╝\n");

    for (int cycle = 0; cycle < 3; cycle++) {
        Serial.printf(">> Cycle %d/3\n", cycle + 1);

        // Quick power OFF
        Serial.println("   Power OFF...");
        digitalWrite(MODEM_POWER_ON, LOW);
        digitalWrite(MODEM_RST, LOW);
        delay(2000);

        // Quick power ON
        Serial.println("   Power ON...");
        digitalWrite(MODEM_RST, HIGH);
        delay(300);
        digitalWrite(MODEM_POWER_ON, HIGH);
        delay(1000);

        // PWRKEY pulse
        Serial.println("   PWRKEY pulse...");
        digitalWrite(MODEM_PWRKEY, HIGH);
        delay(1000);
        digitalWrite(MODEM_PWRKEY, LOW);

        Serial.println("   Waiting 10s for boot...");
        for (int i = 0; i < 10; i++) {
            delay(1000);
            Serial.print(".");
        }
        Serial.println("\n");

        // Test communication
        Serial.println(">> Testing modem...");
        if (testModemCommunication()) {
            return;  // Success!
        }

        Serial.println("   ✗ Cycle failed, trying next...\n");
    }
}

void setup() {
    SerialMon.begin(115200);
    delay(2000);

    Serial.println("\n\n╔════════════════════════════════════════╗");
    Serial.println("║  LILYGO T-SIM7000G QUICK RECOVERY     ║");
    Serial.println("║         (Fast Method)                  ║");
    Serial.println("╚════════════════════════════════════════╝\n");

    Serial.println("Firmware: v1.0 - Quick recovery");
    Serial.println("Method: Rapid power cycles (proven)");
    Serial.println("Time: ~1 minute\n");

    // Initialize pins
    pinMode(MODEM_POWER_ON, OUTPUT);
    pinMode(MODEM_PWRKEY, OUTPUT);
    pinMode(MODEM_RST, OUTPUT);
    digitalWrite(MODEM_PWRKEY, LOW);

    Serial.println("[INIT] Pins initialized");
    Serial.println("[INIT] Starting UART...");
    SerialAT.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);
    delay(500);

    Serial.println("\n════════════════════════════════════════");
    Serial.println("  STARTING RECOVERY");
    Serial.println("════════════════════════════════════════\n");

    // Execute rapid power cycles
    rapidPowerCycles();

    // Final test
    Serial.println(">> Final communication test...");
    if (testModemCommunication()) {
        goto success;
    }

    // Failed
    Serial.println("\n╔════════════════════════════════════════╗");
    Serial.println("║      RECOVERY FAILED                  ║");
    Serial.println("╚════════════════════════════════════════╝\n");

    Serial.println("Recovery unsuccessful after 3 cycles.");
    Serial.println();
    Serial.println("Try:");
    Serial.println("  1. Power off board for 30 seconds");
    Serial.println("  2. Upload LILYGO_Extreme_Recovery.ino (tries 4 methods)");
    Serial.println("  3. Check if SIM7000 LED blinks");
    Serial.println("  4. Verify correct LILYGO board model");
    Serial.println();

    // LED blink = error
    pinMode(12, OUTPUT);
    while (1) {
        digitalWrite(12, LOW);
        delay(300);
        digitalWrite(12, HIGH);
        delay(300);
    }

success:
    Serial.println("\n╔════════════════════════════════════════╗");
    Serial.println("║       ✓ MODEM RECOVERED!              ║");
    Serial.println("╚════════════════════════════════════════╝\n");

    // Auto-configure for Italy
    Serial.println("════════════════════════════════════════");
    Serial.println("  AUTO-CONFIGURING FOR ITALY");
    Serial.println("════════════════════════════════════════\n");

    Serial.println(">> Setting optimal configuration...");

    SerialAT.println("AT+CNMP=2");
    delay(500);
    Serial.println("  CNMP=2 (Auto LTE+GSM)");

    SerialAT.println("AT+CMNB=1");
    delay(500);
    Serial.println("  CMNB=1 (CAT-M preferred)");

    SerialAT.println("AT+CBANDCFG=\"CAT-M\",3,8,20");
    delay(500);
    Serial.println("  Bands: 800/900/1800 MHz (EU)");

    SerialAT.println("AT+CBANDCFG=\"NB-IOT\",8,20");
    delay(500);
    Serial.println("  NB-IoT bands configured");

    SerialAT.println("AT&W");
    delay(1000);
    Serial.println("  Configuration saved to NVM");

    Serial.println("\n>> Rebooting modem to apply...");
    SerialAT.println("AT+CFUN=0");
    delay(3000);

    SerialAT.println("AT+CFUN=1");
    Serial.println("  Waiting 15s for network registration...");
    for (int i = 0; i < 15; i++) {
        delay(1000);
        Serial.print(".");
    }
    Serial.println("\n");

    // Clear buffer
    while (SerialAT.available()) SerialAT.read();

    // Test network
    Serial.println(">> Testing network connection...\n");

    Serial.println("> ATI");
    SerialAT.println("ATI");
    delay(500);
    while (SerialAT.available()) Serial.write(SerialAT.read());

    Serial.println("\n> AT+CPIN?");
    SerialAT.println("AT+CPIN?");
    delay(500);
    while (SerialAT.available()) Serial.write(SerialAT.read());

    Serial.println("\n> AT+CSQ");
    SerialAT.println("AT+CSQ");
    delay(500);
    while (SerialAT.available()) Serial.write(SerialAT.read());

    Serial.println("\n> AT+CREG?");
    SerialAT.println("AT+CREG?");
    delay(500);
    while (SerialAT.available()) Serial.write(SerialAT.read());

    Serial.println("\n> AT+COPS?");
    SerialAT.println("AT+COPS?");
    delay(1000);
    while (SerialAT.available()) Serial.write(SerialAT.read());

    Serial.println("\n\n╔════════════════════════════════════════╗");
    Serial.println("║    RECOVERY & CONFIG COMPLETE!        ║");
    Serial.println("╚════════════════════════════════════════╝\n");

    Serial.println("Modem recovered and configured for Italy!");
    Serial.println();
    Serial.println("Next steps:");
    Serial.println("  1. Check above for signal (+CSQ) and registration (+CREG)");
    Serial.println("  2. If OK: upload your normal firmware");
    Serial.println("  3. If no signal: use AT commands below to troubleshoot");
    Serial.println();
    Serial.println("Configuration applied:");
    Serial.println("  - Mode: Auto LTE+GSM");
    Serial.println("  - Bands: 800/900/1800 MHz (Italy)");
    Serial.println("  - Saved: Permanent (NVM)");
    Serial.println();
    Serial.println("════════════════════════════════════════");
    Serial.println("  AT COMMAND MODE");
    Serial.println("════════════════════════════════════════\n");

    pinMode(12, OUTPUT);
    digitalWrite(12, LOW);  // LED ON = success
}

void loop() {
    // AT command passthrough
    while (SerialAT.available()) {
        SerialMon.write(SerialAT.read());
    }
    while (SerialMon.available()) {
        SerialAT.write(SerialMon.read());
    }
}
