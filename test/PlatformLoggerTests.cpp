#include <ArduinoLogger_platform_logger.h>
#include <CircularBufferLogger.h>
#include <catch.hpp>
#include <string>
#include <test_helper.hpp>

using PlatformLogger = PlatformLogger_t<CircularLogBufferLogger<1024>>;

TEST_CASE("Defaults", "[PlatformLogger]")
{
	// Check default values
	CHECK(0 == PlatformLogger::inst().size());
	CHECK(1024 == PlatformLogger::inst().capacity());
	CHECK(true == PlatformLogger::inst().enabled());
	CHECK(false == PlatformLogger::echo());
	CHECK(LOG_LEVEL_LIMIT() == PlatformLogger::level());

	auto level = PlatformLogger::level(
		static_cast<log_level_e>(static_cast<int>(PlatformLogger::level()) + 1));
	CHECK(LOG_LEVEL_LIMIT() == level);
}

TEST_CASE("PlatformLogger: Clear test", "[PlatformLogger]")
{
	PlatformLogger::clear();
	log_buffer_output.clear();

	PlatformLogger::debug("Hello world\n");
	auto expected_size = strlen("Hello world\n") + prefix_len;
	CHECK(PlatformLogger::size() == expected_size);

	PlatformLogger::flush();

	CHECK(log_buffer_output == std::string_view("<D> Hello world\n"));
	CHECK(0 == PlatformLogger::size());
}

TEST_CASE("PlatformLogger: Flush test", "[PlatformLogger]")
{
	PlatformLogger::clear();
	log_buffer_output.clear();

	PlatformLogger::debug("Hello world\n");
	auto expected_size = strlen("Hello world\n") + prefix_len;
	CHECK(PlatformLogger::size() == expected_size);

	PlatformLogger::clear();

	CHECK(log_buffer_output.size() == 0);
	CHECK(0 == PlatformLogger::size());
}

TEST_CASE("PlatformLogger: Run-time Filtering", "[PlatformLogger]")
{
	// Change level so debug statements should be ignored
	auto original_level = PlatformLogger::level(log_level_e::warning);

	// Logging at an unsupported level should result in no size change
	auto expected_size = PlatformLogger::size();
	PlatformLogger::debug("This should not be added");
	CHECK(expected_size == PlatformLogger::size());

	PlatformLogger::level(original_level);
}

TEST_CASE("PlatformLogger: Log level checks", "[PlatformLogger]")
{
	const char* test_string = "Test str";
	auto expected_size = strlen(test_string) + prefix_len;

	auto original_level = PlatformLogger::level(log_level_e::debug);

	log_buffer_output.clear();
	PlatformLogger::critical(test_string);
	CHECK(expected_size == PlatformLogger::size());
	PlatformLogger::flush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::critical, test_string));

	log_buffer_output.clear();
	PlatformLogger::error(test_string);
	CHECK(expected_size == PlatformLogger::size());
	PlatformLogger::flush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::error, test_string));

	log_buffer_output.clear();
	PlatformLogger::warning(test_string);
	CHECK(expected_size == PlatformLogger::size());
	PlatformLogger::flush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::warning, test_string));

	log_buffer_output.clear();
	PlatformLogger::info(test_string);
	CHECK(expected_size == PlatformLogger::size());
	PlatformLogger::flush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::info, test_string));

	log_buffer_output.clear();
	PlatformLogger::debug(test_string);
	CHECK(expected_size == PlatformLogger::size());
	PlatformLogger::flush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::debug, test_string));

	PlatformLogger::level(original_level);
}

TEST_CASE("PlatformLogger: Log Macro", "[PlatformLogger]")
{
	const char* test_string = "Test str";
	auto expected_size = strlen(test_string) + prefix_len;

	auto original_level = loglevel(log_level_e::debug);

	log_buffer_output.clear();
	logcritical(test_string);
	CHECK(expected_size == PlatformLogger::size());
	logflush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::critical, test_string));

	log_buffer_output.clear();
	logerror(test_string);
	CHECK(expected_size == PlatformLogger::size());
	logflush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::error, test_string));

	log_buffer_output.clear();
	logwarning(test_string);
	CHECK(expected_size == PlatformLogger::size());
	logflush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::warning, test_string));

	log_buffer_output.clear();
	loginfo(test_string);
	CHECK(expected_size == PlatformLogger::size());
	logflush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::info, test_string));

	log_buffer_output.clear();
	logdebug(test_string);
	CHECK(expected_size == PlatformLogger::size());
	logflush();
	CHECK(log_buffer_output == construct_log_string(log_level_e::debug, test_string));

	loglevel(original_level);

	log_buffer_output.clear();
	logcritical(test_string);
	logclear();
	CHECK(0 == PlatformLogger::size());
	CHECK(0 == log_buffer_output.size());

	auto original_echo = logecho(true);
	CHECK(PlatformLogger::echo() == true);
	logecho(false);
	CHECK(PlatformLogger::echo() == false);
	logecho(original_echo);

	auto original_flush = logautoflush(true);
	CHECK(PlatformLogger::auto_flush() == true);
	logautoflush(false);
	CHECK(PlatformLogger::auto_flush() == false);
	logautoflush(original_flush);
}
