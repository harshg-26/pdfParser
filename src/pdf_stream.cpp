#include "pdf_stream.h"
#include "pdf_exception.h"
#include <algorithm>

namespace pdf {

PDFStream::PDFStream() : decoded_(false) {}

PDFStream::PDFStream(std::shared_ptr<PDFObject> dict)
    : dictionary_(dict), decoded_(false) {}

PDFStream::PDFStream(std::shared_ptr<PDFObject> dict, 
                     const std::vector<uint8_t>& data)
    : dictionary_(dict), data_(data), decoded_(false) {}

void PDFStream::set_dictionary(std::shared_ptr<PDFObject> dict) {
    dictionary_ = dict;
}

void PDFStream::set_data(const std::vector<uint8_t>& data) {
    data_ = data;
    decoded_ = false;
}

size_t PDFStream::length() const {
    if (!dictionary_) return 0;
    
    auto length_obj = dictionary_->get("Length");
    if (length_obj && length_obj->is_integer()) {
        return static_cast<size_t>(length_obj->as_integer());
    }
    
    return data_.size();
}

std::string PDFStream::get_filter() const {
    if (!dictionary_) return "";
    
    auto filter_obj = dictionary_->get("Filter");
    if (filter_obj && filter_obj->is_name()) {
        return filter_obj->as_name();
    }
    
    return "";
}

bool PDFStream::is_encoded() const {
    return !get_filter().empty();
}

std::vector<uint8_t> PDFStream::decode_flate() const {
    // Simplified flate decode (would normally use zlib)
    // For demonstration, just return raw data
    return data_;
}

std::vector<uint8_t> PDFStream::decode_ascii_hex() const {
    std::vector<uint8_t> decoded;
    
    for (size_t i = 0; i + 1 < data_.size(); i += 2) {
        uint8_t high = data_[i];
        uint8_t low = data_[i + 1];
        
        auto hex_to_int = [](uint8_t c) -> uint8_t {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return 0;
        };
        
        decoded.push_back((hex_to_int(high) << 4) | hex_to_int(low));
    }
    
    return decoded;
}

std::vector<uint8_t> PDFStream::decode_ascii_85() const {
    // Simplified ASCII85 decode
    // For demonstration, just return raw data
    return data_;
}

std::vector<uint8_t> PDFStream::decode() {
    if (decoded_) return data_;
    
    std::string filter = get_filter();
    
    if (filter.empty()) {
        decoded_ = true;
        return data_;
    }
    
    std::vector<uint8_t> decoded_data;
    
    if (filter == "FlateDecode") {
        decoded_data = decode_flate();
    } else if (filter == "ASCIIHexDecode") {
        decoded_data = decode_ascii_hex();
    } else if (filter == "ASCII85Decode") {
        decoded_data = decode_ascii_85();
    } else {
        throw StreamException("Unsupported filter: " + filter);
    }
    
    data_ = decoded_data;
    decoded_ = true;
    
    return data_;
}

std::string PDFStream::as_string() const {
    return std::string(data_.begin(), data_.end());
}

} // namespace pdf