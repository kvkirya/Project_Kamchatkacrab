#include <Servo.h>

Servo hip_bl;   // pin 9
Servo hip_br;   // pin 8
Servo hip_tl;   // pin 7
Servo hip_tr;   // pin 6

const int HIP_NEUTRAL = 90;
const int SWEEP       = 15;                     // +/- degrees around neutral (30 total)
const int HIP_BACK    = HIP_NEUTRAL - SWEEP;    // 75
const int HIP_FORWARD = HIP_NEUTRAL + SWEEP;    // 105

const int STEP_DELAY = 5;    // ms per degree, higher = slower
const int PAUSE      = 25;   // pause at the end of each stroke

// Set to true for a servo that is mounted mirrored, so "forward" is the same
// physical direction on all four legs. Flip these if a leg moves the wrong way.
const bool INVERT_BL = false;
const bool INVERT_BR = false;
const bool INVERT_TL = false;
const bool INVERT_TR = false;

int pairA = HIP_NEUTRAL;   // current angle of pair A (BR + TL)

// Writes an angle to a servo, mirrored if the servo is inverted
void writeHip(Servo &s, int angle, bool invert) {
  s.write(invert ? 180 - angle : angle);
}

// Pair A (BR + TL) goes to targetA while pair B (BL + TR) goes to the
// opposite angle (180 - targetA), all four moving simultaneously.
void movePairs(int targetA) {
  int dir = (targetA > pairA) ? 1 : -1;
  while (pairA != targetA) {
    pairA += dir;
    int pairB = 180 - pairA;          // opposite motion

    writeHip(hip_br, pairA, INVERT_BR);
    writeHip(hip_tl, pairA, INVERT_TL);
    writeHip(hip_bl, pairB, INVERT_BL);
    writeHip(hip_tr, pairB, INVERT_TR);

    delay(STEP_DELAY);
  }
  delay(PAUSE);
}

void setup() {
  hip_bl.attach(9);
  hip_br.attach(8);
  hip_tl.attach(7);
  hip_tr.attach(6);

  writeHip(hip_bl, HIP_NEUTRAL, INVERT_BL);
  writeHip(hip_br, HIP_NEUTRAL, INVERT_BR);
  writeHip(hip_tl, HIP_NEUTRAL, INVERT_TL);
  writeHip(hip_tr, HIP_NEUTRAL, INVERT_TR);
  delay(1000);

  // start at one end of the stroke so the first cycle is clean
  movePairs(HIP_BACK);
}

void loop() {
  movePairs(HIP_FORWARD);   // BR+TL forward, BL+TR back
  movePairs(HIP_BACK);      // BR+TL back,    BL+TR forward
}