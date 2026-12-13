#include "LogLine.h"

namespace vw::core {

  LogLine::LogLine(std::vector<std::string> &sink) : sink_(sink) {
  }

  LogLine::~LogLine() {
    sink_.push_back(stream_.str());
  }

}
