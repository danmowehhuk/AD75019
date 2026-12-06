// test/test-suite/test-suite.ino
//
// Arduino suite: the shared tests in AD75019Tests.h, plus real-pin tests
// through the pin-number constructor. PCLK=D10(PB4) SCLK=D11(PB5) SIN=D12(PB6).
#include <Arduino.h>
#include <TestTool.h>
#include <AD75019.h>

#include "AD75019Tests.h"

const uint8_t REAL_PCLK = 10;
const uint8_t REAL_SCLK = 11;
const uint8_t REAL_SIN = 12;

void testBeginSetsPins(TestInvocation* t) {
  t->setName(F("begin() makes the pins outputs, PCLK high"));
  AD75019 cpSwitch(REAL_PCLK, REAL_SCLK, REAL_SIN);
  t->verify(cpSwitch.begin(), F("begin() should succeed"));
  t->verify((DDRB & _BV(PB4)) && (DDRB & _BV(PB5)) && (DDRB & _BV(PB6)),
            F("PB4-PB6 should be outputs"));
  t->verify(digitalRead(REAL_PCLK), F("PCLK (D10) should be high"));
  t->verify(!digitalRead(REAL_SCLK), F("SCLK (D11) should be low"));
  t->verify(!digitalRead(REAL_SIN), F("SIN (D12) should be low"));
}

void testFlushOnRealPins(TestInvocation* t) {
  t->setName(F("flush() on real pins ends latched, clock low"));
  AD75019 cpSwitch(REAL_PCLK, REAL_SCLK, REAL_SIN);
  cpSwitch.begin();
  cpSwitch.addRoute(15, 0);
  // The opposite of where flush() leaves them, so it must drive both.
  digitalWrite(REAL_PCLK, LOW);
  digitalWrite(REAL_SCLK, HIGH);
  cpSwitch.flush();
  t->verify(digitalRead(REAL_PCLK), F("PCLK (D10) should end high"));
  t->verify(!digitalRead(REAL_SCLK), F("SCLK (D11) should end low"));
}

void setup() {
  Serial.begin(9600);

  TestFunction tests[] = {
    testBeginSetsPins,
    testFlushOnRealPins,
    testFlushShiftsEveryBitThenLatches,
    testFlushBeforeBeginDoesNothing,
    testClearRemovesRoutes,
    testRemappedPins,
    testBadMappingsRefused,
    testRoutingIsCompact,
    testFlushSendsRouting,
    testFlushRoutingBeforeBeginOnlyLoads,
    testRoutingCopiesAreIndependent,
    testRoutingIgnoresBadPins,
    testRoutingUsesSwitchMapping,
    testBadMappingChangesNothing
  };

  runTestSuiteShowMem(tests, before);
}

void loop() {}
