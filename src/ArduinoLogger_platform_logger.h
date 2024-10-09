#ifndef ARDUINO_LOGGER_PLATFORM_LOGGER_H_
#define ARDUINO_LOGGER_PLATFORM_LOGGER_H_

#include "ArduinoLogger_definitions.h"
#if !defined(__AVR__)
#include <utility>
#endif

/** Declare a static platform logger instance.
 *
 * This class is used to declare a static platform logger instance.
 *
 * Define a platform logger which is templated on the log type:
 *
 * @code
 * using PlatformLogger = PlatformLogger_t<CircularLogBufferLogger<8 * 1024>>;
 * @endcode
 *
 * This `PlatformLogger` type will then work with the logging macros (loginfo(), etc.).
 *
 * The instance can also be grabbed manually:
 *
 * @code
 * PlatformLogger::inst().dump();
 * @endcode
 */
template<class TLogger>
class PlatformLogger_t
{
  public:
	PlatformLogger_t() = default;
	~PlatformLogger_t() = default;

	static TLogger& inst()
	{
		static TLogger logger_;
		return logger_;
	}

	template<typename... Args>
	inline static void critical(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().critical(fmt, args...);
#else
		inst().critical(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void error(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().error(fmt, args...);
#else
		inst().error(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void warning(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().warning(fmt, args...);
#else
		inst().warning(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void info(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().info(fmt, args...);
#else
		inst().info(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void debug(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().debug(fmt, args...);
#else
		inst().debug(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void critical_interrupt(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().critical_interrupt(fmt, args...);
#else
		inst().critical_interrupt(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void error_interrupt(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().error_interrupt(fmt, args...);
#else
		inst().error_interrupt(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void warning_interrupt(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().warning_interrupt(fmt, args...);
#else
		inst().warning_interrupt(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void info_interrupt(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().info_interrupt(fmt, args...);
#else
		inst().info_interrupt(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void debug_interrupt(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().debug_interrupt(fmt, args...);
#else
		inst().debug_interrupt(fmt, std::forward<const Args>(args)...);
#endif
	}

	template<typename... Args>
	inline static void print(const char* fmt, const Args&... args)
	{
#if defined(__AVR__)
		inst().print(fmt, args...);
#else
		inst().print(fmt, std::forward<const Args>(args)...);
#endif
	}

	inline static void flush()
	{
		inst().flush();
	}

	inline static void clear()
	{
		inst().clear();
	}

	inline static log_level_e level(log_level_e l)
	{
		return inst().level(l);
	}

	inline static log_level_e level()
	{
		return inst().level();
	}

	inline static bool echo(bool en)
	{
		return inst().echo(en);
	}

	inline static bool echo()
	{
		return inst().echo();
	}

	inline static bool auto_flush(bool enabled)
	{
		return inst().auto_flush(enabled);
	}

	inline static bool auto_flush()
	{
		return inst().auto_flush();
	}

	inline static bool has_overrun()
	{
		return inst().has_overrun();
	}

	inline static size_t size()
	{
		return inst().size();
	}
};

/** @name Logging Macros
 *
 * The log macros can be overridden by defining them in your platform_logger.h file
 *
 * Warning is the default log level if one is not supplied
 *
 * For more information see @ref docs/development/ExtendingTheFramework/customizing_log_macros.md
 *
 * @{
 */

#if LOG_LEVEL >= LOG_LEVEL_CRITICAL
#ifndef logcritical
#define logcritical(...) PlatformLogger::critical(__VA_ARGS__)
#endif
#else
#define logcritical(...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_ERROR
#ifndef logerror
#define logerror(...) PlatformLogger::error(__VA_ARGS__)
#endif
#else
#define logerror(...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_WARNING
#ifndef logwarning
#define logwarning(...) PlatformLogger::warning(__VA_ARGS__)
#endif
#else
#define logwarning(...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
#ifndef loginfo
#define loginfo(...) PlatformLogger::info(__VA_ARGS__)
#endif
#else
#define loginfo(...)
#endif

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
#ifndef logdebug
#define logdebug(...) PlatformLogger::debug(__VA_ARGS__)
#endif
#else
#define logdebug(...)
#endif

#define logflush() PlatformLogger::flush();
#define loglevel(lvl) PlatformLogger::level(lvl);
#define logecho(en) PlatformLogger::echo(en);
#define logclear() PlatformLogger::clear();
#define logautoflush(en) PlatformLogger::auto_flush(en);

#endif //ARDUINO_LOGGER_PLATFORM_LOGGER_H_
