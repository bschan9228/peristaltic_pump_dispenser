#include <stdint.h>

#define GPIO_BASE   0x50000000UL
#define GPIO_OUTSET (*(volatile uint32_t *)(GPIO_BASE + 0x508))
#define GPIO_OUTCLR (*(volatile uint32_t *)(GPIO_BASE + 0x50C))
#define GPIO_DIRSET (*(volatile uint32_t *)(GPIO_BASE + 0x518))

#define PIN(n) (1UL << (n))

/* P0.xx assignments, per motor_driver.kicad_sch */
#define MTR1_SLEEP 26
#define MTR1_IN1   27
#define MTR1_IN2   28

#define MTR2_SLEEP 29
#define MTR2_IN1   30
#define MTR2_IN2   31

#define MTR3_SLEEP 2
#define MTR3_IN1   3
#define MTR3_IN2   4

#define MTR4_SLEEP 5
#define MTR4_IN1   6
#define MTR4_IN2   7

static void delay(volatile uint32_t ticks)
{
    while (ticks--) { __asm__ volatile ("nop"); }
}

int main(void)
{
    uint32_t sleep_pins = PIN(MTR1_SLEEP) | PIN(MTR2_SLEEP) | PIN(MTR3_SLEEP) | PIN(MTR4_SLEEP);
    uint32_t in1_pins   = PIN(MTR1_IN1)   | PIN(MTR2_IN1)   | PIN(MTR3_IN1)   | PIN(MTR4_IN1);
    uint32_t in2_pins   = PIN(MTR1_IN2)   | PIN(MTR2_IN2)   | PIN(MTR3_IN2)   | PIN(MTR4_IN2);

    GPIO_DIRSET = sleep_pins | in1_pins | in2_pins;

    /* start with all drivers asleep and both inputs low */
    GPIO_OUTCLR = sleep_pins | in1_pins | in2_pins;
    delay(100000);

    /* wake all four DRV8837 channels, drive IN1=1/IN2=0 -> forward on all 4 */
    GPIO_OUTSET = sleep_pins;
    GPIO_OUTCLR = in2_pins;
    GPIO_OUTSET = in1_pins;

    while (1) {
        __asm__ volatile ("nop");
    }
}
