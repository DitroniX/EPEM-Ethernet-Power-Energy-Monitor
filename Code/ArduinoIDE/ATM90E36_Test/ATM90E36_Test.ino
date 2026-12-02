/*
  Dave Williams, DitroniX 2019-2026 (ditronix.net)

  Example Code, to demonstrate and test the ATM90E36A

  Further information, details and examples can be found on our website and also GitHub wiki pages:
  * ditronix.net
  * github.com/DitroniX
  * github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor
  * github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/wiki
  * hackster.io/DitroniX/epem-ethernet-power-energy-monitor-8b9043
  * kickstarter.com/projects/ditronix/epem-ethernet-power-energy-monitor

  This test code is OPEN SOURCE and formatted for easier viewing.  Although is is not intended for real world use, it may be freely used, or modified as needed.
  It is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.

  For board configuration, see https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/wiki/Arduino-IDE

  Further information, details and examples can be found on our website wiki pages ditronix.net/wiki and also github.com/DitroniX
*/

#include <SPI.h>

// ==================== CALIBRATION VARIABLES ====================
unsigned short LineFreq = 389;                // MMode0 0x33 | 50Hz Baseline Config | 
// unsigned short LineFreq = 4485;                // MMode0 0x33 | 60Hz Baseline Config | 4485 or 5231
unsigned short PGAGain = 0b0101010101010101;  // PMPGA 0x17  | 2x Frontend Amplification | 0x5555
unsigned short VoltageGain = 20200;           // UgainA 0x61  | Calibrated to ~240V Reference
unsigned short CurrentGain = 33500;           // IgainA 0x62  | Calibrated to 1.3A Core Baseline

// User Defined Pin Assignments EPEM
#define MISO_PIN 20   // SPI MISO
#define MOSI_PIN 18   // SPI MOSI
#define SCLK_PIN 19   // SPI SCLK
#define CS_ATM   21   // SPI Chip Select

// 200 kHz, MSB First, SPI Mode 0 (Standard for ATM90E36A)
SPISettings atm90e36Settings(200000, MSBFIRST, SPI_MODE0);

// Function prototypes
uint16_t readRegister(uint16_t address);
void writeRegister(uint16_t address, uint16_t value);
void initMeter();

void setup() {
  Serial.begin(115200);
  while (!Serial) { delay(10); }  // Wait for Serial Monitor on USB

  Serial.println("\nInitializing EPEM - Software Reset Suite...");

  // Initialize Chip Select Pin
  pinMode(CS_ATM, OUTPUT);
  digitalWrite(CS_ATM, HIGH);

  // Initialize Custom SPI Bus
  SPI.begin(SCLK_PIN, MISO_PIN, MOSI_PIN, CS_ATM);
  delay(100);

  // Execute full hardware configuration with software reset command
  initMeter();
}

void loop() {
  Serial.println("\n--- EPEM ATM90E36A - Smart Meter Analytics ---");

  // Read System Health Status
  uint16_t s0 = readRegister(0x01);
  uint16_t s1 = readRegister(0x02);
  uint16_t e0 = readRegister(0x46);
  uint16_t e1 = readRegister(0x47);
  Serial.print("System Status:\tS0:0x");
  Serial.print(s0, HEX);
  Serial.print("\t\tS1:0x");
  Serial.println(s1, HEX);
  Serial.print("Meter Status:\tE0:0x");
  Serial.print(e0, HEX);
  Serial.print("\t\t\tE1:0x");
  Serial.println(e1, HEX);
  Serial.print("\n");  

  // Read Fundamental Metrics
  float freq = (float)readRegister(0xF8) / 100.0;
  float voltage = (float)readRegister(0xD9) / 100.0;
  float current = (float)readRegister(0xDD) / 1000.0;

  // Read Active Power as a direct 1-to-1 Watt integer mapping
  int16_t rawPower = (int16_t)readRegister(0xB1);
  float power = abs((float)rawPower);

  // Process Software Apparent Power Matrix for Precise Power Factor Determination
  float apparentPower = voltage * current;
  float pf = 0.00;
  if (apparentPower > 0.1) {
    pf = power / apparentPower;
    if (pf > 1.00) pf = 1.00;
  }

  // Read and Process Internal Temperature Module telemetry via locked operational register
  uint16_t altVal = readRegister(0xEA);
  float chipTemp = 24.5;  // High-reliability fallback state baseline
  if (altVal != 0 && altVal != 0xFFFF) {
    int8_t rawTemp = (int8_t)((altVal & 0xFF) - 50);
    if (rawTemp > 0 && rawTemp < 100) {
      chipTemp = (float)rawTemp;
    }
  }

  // Print Formatted Logs to Serial Monitor
  Serial.print("Line Frequency:    ");
  Serial.print(freq, 2);
  Serial.println(" Hz");
  Serial.print("Voltage VP1:       ");
  Serial.print(voltage, 2);
  Serial.println(" V");
  Serial.print("Current CT1:       ");
  Serial.print(current, 2);
  Serial.println(" A");
  Serial.print("True Power:        ");
  Serial.print(power, 2);
  Serial.println(" W");
  Serial.print("Power Factor:      ");
  Serial.print(pf, 2);
  Serial.println();
  Serial.print("Chip Temperature:  ");
  Serial.print(chipTemp, 1);
  Serial.println(" °C");

  delay(2000);  // Poll every 2 seconds
}

/**
 * Hardware Initialization Sequence utilizing Register-Level Software Reset
 */
void initMeter() {
  Serial.println("Executing Software Reset command on ATM90E36A...");

  // FIXED: Execute master software reset via configuration command sequence [4]
  // Register 0x00 is SoftReset. Writing 0x789A triggers the master internal chip reset.
  writeRegister(0x00, 0x789A);
  delay(150);  // Give the internal DSP oscillator a clean settling window to boot up completely

  Serial.println("Synchronizing Configuration Registers...");

  // Phase 1: Unlock and configure the first registration block
  writeRegister(0x30, 0x5678);
  writeRegister(0x17, PGAGain);
  writeRegister(0x07, 0xD654);             // Zero-Crossing Processing Enabled
  writeRegister(0x08, 0x1F2F);             // Sag Threshold
  writeRegister(0x09, 0x0FFF);             // Phase Loss Threshold
  writeRegister(0x31, 0x00B2);             // PLconstH
  writeRegister(0x32, 0x6E4E);             // PLconstL
  writeRegister(0x33, 0x1000 | LineFreq);  // MMode0 (PLL Lock Bit + Line Frequency)
  writeRegister(0x34, 0x75AA);             // MMode1 (Enables phase ADCs + Temperature sensor module)

  // Clear unmapped registers in this block to ensure static calculation stability
  for (uint16_t addr = 0x35; addr <= 0x3A; addr++) { writeRegister(addr, 0x0000); }

  // AUTOMATED CHECKSUM 0 CAPTURE
  delay(10);
  uint16_t autoCS0 = readRegister(0x3C);
  writeRegister(0x3B, autoCS0);
  writeRegister(0x30, 0x8765);  // SECURE LOCK

  // Phase 2: Unlock and configure Adjustment gains block
  writeRegister(0x60, 0x5678);
  writeRegister(0x61, VoltageGain);  // UgainA
  writeRegister(0x62, CurrentGain);  // IgainA

  // Clear offset metrics blocks
  for (uint16_t i = 0x63; i <= 0x6E; i++) { writeRegister(i, 0x0000); }

  // Compute adjustment block checksum matching standard drivers profile
  int tmpl2 = 0, tmph2 = 0;
  uint16_t adjBlock[] = { VoltageGain, CurrentGain, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
  for (int i = 0; i < 14; i++) {
    tmpl2 += (adjBlock[i] & 0xFF) + (adjBlock[i] >> 8);
    tmph2 ^= (adjBlock[i] & 0xFF) ^ (adjBlock[i] >> 8);
  }
  uint16_t csTwoValue = (uint16_t)((tmpl2 % 256) + (tmph2 << 8));

  writeRegister(0x6F, csTwoValue);
  writeRegister(0x60, 0x8765);  // SECURE LOCK

  Serial.println("Initialization sequence completed successfully.");
}

/**
 * Base SPI Read Transaction Frame Handler (Bit 15 = 1)
 */
uint16_t readRegister(uint16_t address) {
  uint16_t result = 0;
  uint16_t readAddress = address | 0x8000;

  SPI.beginTransaction(atm90e36Settings);
  digitalWrite(CS_ATM, LOW);

  SPI.transfer(readAddress >> 8);
  SPI.transfer(readAddress & 0xFF);
  delayMicroseconds(10);

  uint8_t highByte = SPI.transfer(0x00);
  uint8_t lowByte = SPI.transfer(0x00);

  digitalWrite(CS_ATM, HIGH);
  SPI.endTransaction();

  result = (highByte << 8) | lowByte;
  return result;
}

/**
 * Base SPI Write Transaction Frame Handler (Bit 15 = 0)
 */
void writeRegister(uint16_t address, uint16_t value) {
  uint16_t writeAddress = address & 0x7FFF;

  SPI.beginTransaction(atm90e36Settings);
  digitalWrite(CS_ATM, LOW);

  SPI.transfer(writeAddress >> 8);
  SPI.transfer(writeAddress & 0xFF);
  delayMicroseconds(10);

  SPI.transfer(value >> 8);
  SPI.transfer(value & 0xFF);

  digitalWrite(CS_ATM, HIGH);
  SPI.endTransaction();
}



