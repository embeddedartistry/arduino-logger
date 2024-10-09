#ifndef ARDUINO_LOGGER_H_
#define ARDUINO_LOGGER_H_

/** Include this header to access everything
 *
 * This header is now the convenient include-it-all header for this library.
 *
 * The previous content of this library has been refactored to reduce the
 * immensity of this header, allowing you to better find what you need.
 *
 * It also allows for more granular inclusion in the event that you only want
 * specific aspects of the library (e.g., only the LoggerBase and not the
 * PlatformLogger_t or associated macros).
 */

#include "ArduinoLogger_base.h"
#include "ArduinoLogger_platform_logger.h"

#endif // ARDUINO_LOGGER_H_
