#pragma once

#include <string>
#include <fstream>
#include <array>
#include <cstdint>
#include <cstddef>

constexpr size_t PAGE_SIZE = 4096;
constexpr size_t RECORD_SIZE = 291;
constexpr size_t ENTITIES_PER_PAGE = PAGE_SIZE / RECORD_SIZE; // 14
constexpr size_t MAX_PAGES = 100;
constexpr size_t MAX_ENTITIES = ENTITIES_PER_PAGE * MAX_PAGES; // 1400

struct Page {
    uint8_t data[PAGE_SIZE]{0};
    bool is_dirty{false};
};

class Pager {
public:
    explicit Pager(const std::string& filename);
    ~Pager();

   
    Page* get_page(size_t page_index);


    void flush(size_t page_index);


    void close();

    [[nodiscard]] uint32_t get_file_length() const { return file_length_; }

private:
    std::fstream file_stream_;
    uint32_t file_length_{0};
    std::array<Page*, MAX_PAGES> pages_{nullptr};
};