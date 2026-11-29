//! check https://github.com/gabime/spdlog/wiki/Sinks#implementing-your-own-sink

#include "spdlog/sinks/base_sink.h"
#include <dlt/dlt.h>

template <typename Mutex>
class dlt_sink : public spdlog::sinks::base_sink<Mutex> {
public:
  explicit dlt_sink(DltContext &ctx) : ctx_{ctx} {}

protected:
  void sink_it_(const spdlog::details::log_msg &msg) override {
    // log_msg is a struct containing the log entry info like level, timestamp,
    // thread id etc. msg.payload (before v1.3.0: msg.raw) contains pre
    // formatted log

    // If needed (very likely but not mandatory), the sink formats the message
    // before sending it to its final destination:
    spdlog::memory_buf_t formatted;
    spdlog::sinks::base_sink<Mutex>::formatter_->format(msg, formatted);
    auto message = fmt::to_string(formatted);
    DLT_LOG(ctx_, map_level(msg.level), DLT_CSTRING(message.c_str()));
  }

  static DltLogLevelType map_level(const spdlog::level::level_enum level) {
    switch (level) {
    case spdlog::level::trace:
      return DltLogLevelType::DLT_LOG_VERBOSE;
    case spdlog::level::debug:
      return DltLogLevelType::DLT_LOG_DEBUG;
    case spdlog::level::info:
      return DltLogLevelType::DLT_LOG_INFO;
    case spdlog::level::warn:
      return DltLogLevelType::DLT_LOG_WARN;
    case spdlog::level::err:
      return DltLogLevelType::DLT_LOG_ERROR;
    case spdlog::level::critical:
      return DltLogLevelType::DLT_LOG_FATAL;
    case spdlog::level::off:
      return DltLogLevelType::DLT_LOG_OFF;
    case spdlog::level::n_levels:
      return DltLogLevelType::DLT_LOG_MAX;
    default:
      return DltLogLevelType::DLT_LOG_INFO;
    }
  }

  void flush_() override {}

private:
  DltContext &ctx_;
};

#include "spdlog/details/null_mutex.h"
#include <mutex>
using dlt_sink_mt = dlt_sink<std::mutex>;
using dlt_sink_st = dlt_sink<spdlog::details::null_mutex>;
