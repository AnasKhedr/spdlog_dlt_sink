#include "dltsink.hpp"
#include "spdlog/spdlog.h"
#include <dlt/dlt.h>
#include <spdlog/logger.h>

DLT_DECLARE_CONTEXT(ctx)

int main() {
  DLT_REGISTER_APP("TAPP", "Test Application for Logging");

  DLT_REGISTER_CONTEXT(ctx, "TES1", "Test Context for Logging");
  {
    auto sink = std::make_shared<dlt_sink_mt>(ctx);
    sink->set_pattern("[%H:%M:%S] [%l] %v");

    // Wrap it in a logger and replace spdlog's default logger
    auto logger = std::make_shared<spdlog::logger>("default", sink);
    spdlog::set_default_logger(logger);
    logger->info("Anas {}", 15);

    spdlog::info("Welcome to spdlog!");
    spdlog::set_pattern("[%H:%M:%S %z] [%n] [%^---%L---%$] [thread %t] %v");
    spdlog::sinks_init_list sink_list = {sink};
  }

  DLT_LOG(ctx, DLT_LOG_ERROR, DLT_CSTRING("This is an error"));

  DLT_UNREGISTER_CONTEXT(ctx);
  DLT_UNREGISTER_APP();
  return 0;
}