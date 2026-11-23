//LED on when button pressed. LED off when button released.
#include <stdint.h>
#include "msp.h"
#include "GPIO.h"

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

    P1->IES |= BIT1; //high to low
    P1->IFG &= ~BIT1;
    P1->IE |= BIT1;
    NVIC_EnableIRQ(PORT1_IRQn);
    __enable_irq();

    while (1) {
    }
}

void PORT1_IRQHandler(void) {
    P1->IFG &= ~BIT1;

    GPIO_Value buttonState;
    GPIO_read(GPIO_PORT_1, 1, &buttonState);

    if (buttonState == GPIO_LOW) {
        GPIO_write(GPIO_PORT_1, 0, GPIO_HIGH); //falling edge
        P1->IES &= ~BIT1;
    }
    else {
        GPIO_write(GPIO_PORT_1, 0, GPIO_LOW); //rising edge
        P1->IES |= BIT1;
    }
}
