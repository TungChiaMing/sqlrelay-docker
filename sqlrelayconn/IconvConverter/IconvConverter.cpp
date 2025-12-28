#include "IconvConverter.hpp"

IconvConverter::IconvConverter(std::string_view to_charset,
                           std::string_view from_charset)
{
    cd_ = iconv_open(to_charset.data(), from_charset.data());
    if (cd_ == (iconv_t)-1) {
        throw std::runtime_error("iconv_open failed");
    }
}

IconvConverter::~IconvConverter() {
    if (cd_ != (iconv_t)-1) {
        iconv_close(cd_);
    }
}
std::string IconvConverter::convert(std::string_view input) {
    char* in_ptr = const_cast<char*>(input.data());
    size_t in_bytes_left = input.size();

    constexpr size_t MULTIPLIER = 4;
    size_t out_max = input.size() * MULTIPLIER;
    std::vector<char> outbuf(out_max);

    char* out_ptr = outbuf.data();
    size_t out_bytes_left = out_max;

    size_t ret = iconv(cd_, &in_ptr, &in_bytes_left,
                       &out_ptr, &out_bytes_left);

    if (ret == (size_t)-1) {
        iconv(cd_, nullptr, nullptr, nullptr, nullptr);
        throw std::runtime_error(
            "iconv failed, errno=" + std::to_string(errno)
        );
    }

    return std::string(outbuf.data(), out_max - out_bytes_left);
}