#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

#define GPIO_PIN_COUNT 8
#define GPIO_PORT_COUNT 2

typedef enum {
    GPIO_INPUT,
    GPIO_OUTPUT,
    GPIO_INPUT_PULLUP,
    GPIO_INPUT_PULLDOWN
} GPIO_Direction;

typedef enum {
    GPIO_LOW,
    GPIO_HIGH
} GPIO_Value;

typedef enum {
    GPIO_STATUS_SUCCESS,
    GPIO_STATUS_INVALID_PIN,
    GPIO_STATUS_INVALID_PORT,
    GPIO_STATUS_INVALID_STATE,
    GPIO_STATUS_INVALID_ARGUMENT
} GPIO_Status;

/**
 * @brief GPIO ports currently supported by this driver.
 */
typedef enum {
    GPIO_PORT_1,
    GPIO_PORT_2
} GPIO_Port;

/**
 * @brief Initializes a GPIO pin with the requested configuration.
 *
 * @note Reinitializing a pin that's already configured as an output may change its physical level.
 *
 * @param port GPIO port to configure.
 * @param pin Pin number (0-7).
 * @param direction Requested GPIO direction and resistor configuration.
 * @param initialOutputValue Initial output value when direction is GPIO_OUTPUT.
 *                           Ignored for input configurations.
 *
 * @return GPIO_STATUS_SUCCESS on success.
 * @return GPIO_STATUS_INVALID_PIN if the pin number is invalid.
 * @return GPIO_STATUS_INVALID_PORT if the port is invalid.
 * @return GPIO_STATUS_INVALID_ARGUMENT if direction is invalid or
 *                                      if initialOutputValue is invalid when configuring an outpu.
 */
GPIO_Status GPIO_init(GPIO_Port port, uint8_t pin, GPIO_Direction direction, GPIO_Value initialOutputValue);

/**
 * @brief Writes the requested logic level to an initialized GPIO output pin. 
 *
 * @note GPIO_init() must be called before using GPIO_write().
 *
 * @param port GPIO port containing the pin.
 * @param pin Pin number (0-7).
 * @param value Logic level to write (GPIO_LOW or GPIO_HIGH).
 *
 * @return GPIO_STATUS_SUCCESS on success.
 * @return GPIO_STATUS_INVALID_PIN if pin number is invalid.
 * @return GPIO_STATUS_INVALID_PORT if port is invalid.
 * @return GPIO_STATUS_INVALID_ARGUMENT if value not GPIO_LOW nor GPIO_HIGH.
 * @return GPIO_STATUS_INVALID_STATE if the pin has not been initialized or
 *                                   if the pin is not currently configured as an output.
*/
GPIO_Status GPIO_write(GPIO_Port port, uint8_t pin, GPIO_Value value);

/**
 * @brief Reads the physical logic level at an initialized GPIO pin.
 *
 * @note GPIO_init() must be called before using GPIO_read().
 * @note Both input and output pins can be read.
 * @note The function reads the physical pin level through PxIN,
 *       not the output latch through PxOUT.
 *
 * @param port GPIO port containing the pin.
 * @param pin Pin number (0-7).
 * @param resultValue Pointer to store the logic level read at the GPIO pin.
 *
 * @return GPIO_STATUS_SUCCESS on success.
 * @return GPIO_STATUS_INVALID_PIN if pin number is invalid.
 * @return GPIO_STATUS_INVALID_PORT if port is invalid.
 * @return GPIO_STATUS_INVALID_ARGUMENT if resultValue is NULL.
 * @return GPIO_STATUS_INVALID_STATE if the pin has not been initialized.
*/
GPIO_Status GPIO_read(GPIO_Port port, uint8_t pin, GPIO_Value * resultValue);

#endif
