#include "sample.h"
#include "functions.h"	

// === GLOBAL VARIABLES ===
extern volatile uint32_t double_jump;
extern volatile uint8_t is_k1;
// === MR ===
uint32_t s_to_mr(uint32_t seconds, uint32_t timer_freq, uint32_t prescaler);
uint32_t hz_to_mr(uint32_t hz, uint32_t timer_freq, uint32_t prescaler);
uint32_t ms_to_mr(uint32_t ms, uint32_t timer_freq, uint32_t prescaler);

// === BIT MANIPULATION ===
uint8_t exor_4_bytes(uint32_t v);
uint8_t or_4_bytes(uint32_t v);
uint8_t and_4_bytes(uint32_t v);
uint8_t not(uint8_t v);

// === HELPERS ===
void init();
void blink_leds_value(uint8_t v);
void blink_all_leds();
