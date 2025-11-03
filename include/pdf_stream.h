#ifndef PDF_STREAM_H
#define PDF_STREAM_H

#include "pdf_object.h"
#include <vector>
#include <memory>

namespace pdf {

class PDFStream {
private:
    std::shared_ptr<PDFObject> dictionary_;
    std::vector<uint8_t> data_;
    bool decoded_;

    std::vector<uint8_t> decode_flate() const;
    std::vector<uint8_t> decode_ascii_hex() const;
    std::vector<uint8_t> decode_ascii_85() const;

public:
    PDFStream();
    explicit PDFStream(std::shared_ptr<PDFObject> dict);
    PDFStream(std::shared_ptr<PDFObject> dict, const std::vector<uint8_t>& data);

    void set_dictionary(std::shared_ptr<PDFObject> dict);
    void set_data(const std::vector<uint8_t>& data);
    
    const std::shared_ptr<PDFObject>& dictionary() const { return dictionary_; }
    const std::vector<uint8_t>& data() const { return data_; }
    
    std::vector<uint8_t> decode();
    std::string as_string() const;
    
    size_t length() const;
    std::string get_filter() const;
    bool is_encoded() const;
};

} // namespace pdf

#endif // PDF_STREAM_H