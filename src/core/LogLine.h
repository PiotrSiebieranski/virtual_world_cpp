#pragma once

#include <sstream>
#include <string>
#include <vector>

namespace vw::core {

  class LogLine {
  public:
    explicit LogLine(std::vector<std::string> &sink);
    LogLine(const LogLine &) = delete;
    LogLine &operator=(const LogLine &) = delete;
    ~LogLine();

    template <typename T> LogLine &operator<<(const T &value) {
      stream_ << value;
      return *this;
    }

  private:
    std::vector<std::string> &sink_;
    std::ostringstream stream_;
  };

}
