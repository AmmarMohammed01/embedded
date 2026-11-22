#include "msp.h"
#include "GPIO.h"

int main(void)
{
    // Stop watchdog timer
    WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;

    // Initialize P1.0 as output, initially LOW
    GPIO_Status status = GPIO_init(
        GPIO_PORT_1,
        0,
        GPIO_OUTPUT,
        GPIO_LOW
    );

    if (status != GPIO_STATUS_SUCCESS) {
        while (1) {
        }
    }

    status = GPIO_init(GPIO_PORT_1, 1, GPIO_INPUT_PULLUP, GPIO_HIGH);
    if (status != GPIO_STATUS_SUCCESS) {
        while (1) {
        }
    }

    // Turn LED1 ON
    // GPIO_write(GPIO_PORT_1, 0, GPIO_HIGH);

    GPIO_Value buttonState;
    while (1) {
        status = GPIO_read(GPIO_PORT_1, 1, &buttonState);
        if (status != GPIO_STATUS_SUCCESS) {
            continue;
        }

        if (buttonState == GPIO_LOW) {
            status = GPIO_write(GPIO_PORT_1, 0, GPIO_HIGH); //LED ON
            if (status != GPIO_STATUS_SUCCESS) {
                continue;
            }
        } else {
            status = GPIO_write(GPIO_PORT_1, 0, GPIO_LOW); //LED OFF
            if (status != GPIO_STATUS_SUCCESS) {
                continue;
            }
        }
    }
}
