// test/test-suite-avr/test-suite-avr.cpp
//
// Bare-metal AVR port of ../test-suite/test-suite.ino (NO_ARDUINO): the
// shared tests, plus real-pin tests through BareMetalHAL callbacks.
#include <BareMetalHAL.h>
#include <TestTool.h>
#include <AD75019.h>
#include <avr/io.h>

#include "../test-suite/AD75019Tests.h"

using namespace BareMetalHAL;

void halPinMode(uint8_t pinId, uint8_t mode) {
  pinMode(pinId, mode);
}

void halWrite(uint8_t pinId, uint8_t value) {
  digitalWrite(pinId, value);
}

void testBeginSetsPins(TestInvocation* t) {
  t->setName(F("begin() makes the pins outputs, PCLK high"));
  AD75019 cpSwitch(pin(Port::B, 4), pin(Port::B, 5), pin(Port::B, 6), halPinMode, halWrite);
  t->verify(cpSwitch.begin(), F("begin() should succeed"));
  t->verify((DDRB & _BV(PB4)) && (DDRB & _BV(PB5)) && (DDRB & _BV(PB6)),
            F("PB4-PB6 should be outputs"));
  t->verify(PORTB & _BV(PB4), F("PCLK (PB4) should be high"));
  t->verify(!(PORTB & _BV(PB5)), F("SCLK (PB5) should be low"));
  t->verify(!(PORTB & _BV(PB6)), F("SIN (PB6) should be low"));
}

void testFlushOnRealPins(TestInvocation* t) {
  t->setName(F("flush() on real pins ends latched, clock low"));
  AD75019 cpSwitch(pin(Port::B, 4), pin(Port::B, 5), pin(Port::B, 6), halPinMode, halWrite);
  cpSwitch.begin();
  cpSwitch.addRoute(15, 0);
  // The opposite of where flush() leaves them, so it must drive both.
  digitalWrite(pin(Port::B, 4), LOW);
  digitalWrite(pin(Port::B, 5), HIGH);
  cpSwitch.flush();
  t->verify(PORTB & _BV(PB4), F("PCLK (PB4) should end high"));
  t->verify(!(PORTB & _BV(PB5)), F("SCLK (PB5) should end low"));
}

int main() {
  BareMetalHAL::Uart0::begin(9600);
  BareMetalHAL::timingInit();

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

  while (true) {}
  return 0;
}
