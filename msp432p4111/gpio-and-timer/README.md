# About
Microcontroller Application for MSP432P4111 that:
- turns on an LED when button pressed down.
- turns off the LED when button released.
- debounce of 20ms to obtain a stable button state reading.
- gpio interrupt and timer_a interrupt used.

# Concepts Covered:
- GPIO edge detection and interrupt flags.
- NVIC interrupt handling.
- Timer_A configuration and compare interrupts.
- ISR-to-main-loop communication using a volatile flag.
- Atomic access to shared state.
- Mechanical switch debouncing.
- Changing edge detection based on the current button state.

# How the debounce implementation works
1. GPIO detects an edge: Pressing or releasing S1 triggers PORT1_IRQHandler.

2. GPIO interrupt is disabled: This prevents switch bounce from repeatedly triggering the GPIO ISR.


3. Timer_A starts: It counts for approximately 20 ms.

4. Timer_A interrupt fires: TA0_0_IRQHandler stops the timer, clears CCIFG, and sets debounceComplete.

5. Main loop processes the event: It reads the physical button state, updates the LED, selects the opposite GPIO edge, clears the GPIO interrupt flag, and re-enables the GPIO interrupt.

# Debug Notes

```C
/*
Debug

Breakpoints:
- line 106: P1->IFG &= ~BIT1;
- line 111: TIMER_A0->CTL |= TIMER_A_CTL_MC__UP; // start TIMER_A in Up mode
- line 117: TIMER_A0->CTL &= ~TIMER_A_CTL_MC_MASK; //Timer_A Stop mode

Successfully able to reach each of the breakpoints an step over.
Issue:
- After exiting (stepping over) TA0 handler, cpu returns to the line it was running in main().
- When stepping over the line in main(), cpu returns to TA0 handler.

Noticed:
- CCIFG (capture compare interrupt flag) is always set to 1, it never clears.
- Policy: page 795 of TRM states software can set and clear CCIFG. so it is application programmer's responsibility to clear CCIFG.

*/
```
