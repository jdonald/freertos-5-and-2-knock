#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#define LED_PIN LED_BUILTIN

// Timing constants (milliseconds)
#define EIGHTH_NOTE  150
#define QUARTER_NOTE 300
#define DOTTED_QTR   450
#define NOTE_GAP      30  // silence between adjacent notes
#define PHRASE_REST  300  // rest between "cut" and "two"

// A single note event: LED on for on_ms, then off for off_ms
struct NoteEvent {
    uint16_t on_ms;
    uint16_t off_ms;
};

// "Shave and a Haircut, Two Bits" rhythm pattern
//
//   Shave  and  a   hair - cut   ...  two   bits
//    |      |   |    |      |          |      |
//   n1     n2  n3   n4    n5         n6     n7
//
static const NoteEvent pattern[] = {
    { QUARTER_NOTE - NOTE_GAP, NOTE_GAP },      // 1: "Shave"  (quarter)
    { EIGHTH_NOTE  - NOTE_GAP, NOTE_GAP },      // 2: "and"    (eighth)
    { EIGHTH_NOTE  - NOTE_GAP, NOTE_GAP },      // 3: "a"      (eighth)
    { QUARTER_NOTE - NOTE_GAP, NOTE_GAP },      // 4: "hair"   (quarter)
    { DOTTED_QTR   - NOTE_GAP, PHRASE_REST },   // 5: "cut"    (dotted quarter + phrase rest)
    { QUARTER_NOTE - NOTE_GAP, NOTE_GAP },      // 6: "two"    (quarter)
    { DOTTED_QTR,              0 },             // 7: "bits"   (dotted quarter, final)
};

#define PATTERN_LENGTH (sizeof(pattern) / sizeof(pattern[0]))

// FreeRTOS task: play the blink pattern once, then suspend forever.
void vBlinkTask(void *pvParameters) {
    (void)pvParameters;

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    for (uint8_t i = 0; i < PATTERN_LENGTH; i++) {
        digitalWrite(LED_PIN, HIGH);
        vTaskDelay(pdMS_TO_TICKS(pattern[i].on_ms));

        digitalWrite(LED_PIN, LOW);
        if (pattern[i].off_ms > 0) {
            vTaskDelay(pdMS_TO_TICKS(pattern[i].off_ms));
        }
    }

    // Pattern complete — LED stays off, task suspends permanently.
    vTaskSuspend(NULL);
}

void setup() {
    xTaskCreate(
        vBlinkTask,
        "Blink",
        128,   // stack size in words (256 bytes)
        NULL,
        1,     // priority (above idle)
        NULL
    );
    // The FreeRTOS scheduler starts automatically when setup() returns.
}

void loop() {
    // Not reached — FreeRTOS scheduler has taken over.
}
