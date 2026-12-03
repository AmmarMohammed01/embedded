//LED on when button pressed. LED off when button released.
//Interrupts basically in charge of detecting if button is pressed/released and allowing debounce time
//main loop actually reads the stable GPIO value state.
#include <stdint.h>
#include "msp.h"
#include "GPIO.h"

static void TimerA_init(void);
static void GPIO_interrupt_init(void);

volatile uint8_t debounceComplete = 0;

int main(void)
{
    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;

    GPIO_Status status = GPIO_init(GPIO_PORT_1, 0, GPIO_OUTPUT, GPIO_LOW); //LED

    if (status != GPIO_STATUS_SUCCESS) {
        while (1) {
        }
    }

    status = GPIO_init(GPIO_PORT_1, 1, GPIO_INPUT_PULLUP, GPIO_HIGH); //button
    if (status != GPIO_STATUS_SUCCESS) {
        while (1) {
        }
    }

    TimerA_init();
    GPIO_interrupt_init();

    __enable_irq();

    uint8_t debounceFlag = 0;
    while (1) {
        // read & clear debounceComplete atomically
        uint32_t primask = __get_PRIMASK();
        __disable_irq();
        debounceFlag = debounceComplete;
        debounceComplete = 0;
        //__enable_irq(); //not needed since PRIMASK will restore previous interrupt state

        //restore previous interrupt state
        // Forgot how to exactly do it, I remember seeing PRIMASK in examples. msp.h gets CMSIS definitions.
        __set_PRIMASK(primask);

        //if flag set
        if (debounceFlag) {
            GPIO_Value buttonState;
            status = GPIO_read(GPIO_PORT_1, 1, &buttonState);
            if (status != GPIO_STATUS_SUCCESS) {
                while (1) {
                }
            }

            if (buttonState == GPIO_LOW) {
                status = GPIO_write(GPIO_PORT_1, 0, GPIO_HIGH);
                if (status != GPIO_STATUS_SUCCESS) {
                    while (1) {
                    }
                }
                P1->IES &= ~BIT1; // detect rising edge
            }
            else {
                status = GPIO_write(GPIO_PORT_1, 0, GPIO_LOW);
                if (status != GPIO_STATUS_SUCCESS) {
                    while (1) {
                    }
                }
                P1->IES |= BIT1; // detect falling edge
            }
            P1->IFG &= ~BIT1; //clear p1.1 flag
            P1->IE |= BIT1; //re-enable p1.1 interrupt
        }
    }
}

static void TimerA_init(void) {
    TIMER_A0->CTL = TIMER_A_CTL_SSEL__SMCLK | TIMER_A_CTL_MC__STOP | TIMER_A_CTL_ID__8;
    TIMER_A0->EX0 = TIMER_A_EX0_IDEX__8;

    // 3,000,000Hz / 64 = 46,875Hz
    // 46,875 ticks per second, then 1 tick takes 21.33us
    // how many ticks for 20ms (20ms is for button debounce)?
    // 0.02s / 1s = n_ticks / 46,875 ticks. n_ticks = 46,875 * 0.02s = 937.5 ticks.
    // Ticks needed 938, timer counts 0 to 937
    TIMER_A0->CCR[0] = 937;

    TIMER_A0->CCTL[0] = TIMER_A_CCTLN_CCIE;

    TIMER_A0->R = 0;

    NVIC_EnableIRQ(TA0_0_IRQn);
}

static void GPIO_interrupt_init(void) {
    P1->IES |= BIT1; //high to low
    P1->IFG &= ~BIT1; //clear flag
    P1->IE |= BIT1; //enable p1.1 interrupt
    NVIC_EnableIRQ(PORT1_IRQn);
}

// Disable P1.1 Interrupt & start Timer_A0 count 20ms
void PORT1_IRQHandler(void) {
    //P1->IFG &= ~BIT1; // clear p1.1 interrupt flag

    //better implementation, since this ISR is called for any PORT1 pins interrupt (pins 0-7)
    if (P1->IFG & BIT1) {
        P1->IFG &= ~BIT1;
        P1->IE &= ~BIT1; // disable p1.1 interrupts

        TIMER_A0->R = 0; // reset timer_a counter

        TIMER_A0->CTL |= TIMER_A_CTL_MC__UP; // start TIMER_A in Up mode
    }
}

// Stop timer, notify main that debounce interval expired
void TA0_0_IRQHandler(void) {
    //don't need to clear interrupt flag, ccr0 takes care of it
    TIMER_A0->CTL &= ~TIMER_A_CTL_MC_MASK; //Timer_A Stop mode
    TIMER_A0->CCTL[0] &= ~TIMER_A_CCTLN_CCIFG;
    debounceComplete = 1; //notify main() debounce done
}

/*
Debug

Breakpoints:
- line 110
- line 115
- line 122

Successfully able to reach each of the breakpoints an step over.
Issue:
- After exiting (stepping over) TA0 handler, cpu returns to the line it was running in main().
- When stepping over the line in main(), cpu returns to TA0 handler.

Noticed:
- CCIFG (capture compare interrupt flag) is always set to 1, it never clears.
- Policy: page 795 of TRM states software can set and clear CCIFG. so it is application programmer's responsibility to clear CCIFG.

*/
