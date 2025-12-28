#pragma once

#include <iconv.h>
#include <vector>
#include <string>
#include <string_view>
#include <stdexcept>
#include <cerrno>


class IconvConverter {
public:
    IconvConverter(std::string_view to_charset,
                   std::string_view from_charset);

    ~IconvConverter();

    IconvConverter(const IconvConverter&) = delete;
    IconvConverter& operator=(const IconvConverter&) = delete;

    IconvConverter(IconvConverter&& other) noexcept : cd_(other.cd_) {
        other.cd_ = (iconv_t)-1;
    }

    IconvConverter& operator=(IconvConverter&& other) noexcept {
        if (this != &other) {
            if (cd_ != (iconv_t)-1) {
                iconv_close(cd_);
            }
            cd_ = other.cd_;
            other.cd_ = (iconv_t)-1;
        }
        return *this;
    }

    std::string convert(std::string_view input);

private:
    iconv_t cd_;
};