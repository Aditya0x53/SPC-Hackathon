#include "../include/pager.hpp"
#include <iostream>
#include <cstring>

Pager::Pager(const std::string& filename) {
    file_stream_.open(filename, std::ios::in | std::ios::out | std::ios::binary);

    // If file doesn't exist, create it
    if (!file_stream_.is_open()) {
        file_stream_.clear();
        file_stream_.open(filename, std::ios::out | std::ios::binary);
        file_stream_.close();
        file_stream_.open(filename, std::ios::in | std::ios::out | std::ios::binary);
    }

    if (file_stream_.is_open()) {
        file_stream_.seekg(0, std::ios::end);
        file_length_ = static_cast<uint32_t>(file_stream_.tellg());
    }
}

Pager::~Pager() {
    close();
}

Page* Pager::get_page(size_t page_index) {
    if (page_index >= MAX_PAGES) {
        return nullptr;
    }

    // Lazy Loading: Load from disk only when requested
    if (pages_[page_index] == nullptr) {
        auto* page = new Page();
        uint32_t num_pages = file_length_ / PAGE_SIZE;

        if (file_length_ % PAGE_SIZE != 0) {
            num_pages += 1;
        }

        if (page_index < num_pages) {
            file_stream_.seekg(page_index * PAGE_SIZE, std::ios::beg);
            file_stream_.read(reinterpret_cast<char*>(page->data), PAGE_SIZE);
            if (file_stream_.bad()) {
                std::cerr << "Error reading page from disk.\n";
            }
        }

        pages_[page_index] = page;
    }

    return pages_[page_index];
}

void Pager::flush(size_t page_index) {
    if (pages_[page_index] == nullptr || !pages_[page_index]->is_dirty) {
        return;
    }

    file_stream_.seekp(page_index * PAGE_SIZE, std::ios::beg);
    file_stream_.write(reinterpret_cast<const char*>(pages_[page_index]->data), PAGE_SIZE);
    file_stream_.flush();

    pages_[page_index]->is_dirty = false;

    // Update length tracker if file grew
    uint32_t page_end_offset = (page_index + 1) * PAGE_SIZE;
    if (page_end_offset > file_length_) {
        file_length_ = page_end_offset;
    }
}

void Pager::close() {
    for (size_t i = 0; i < MAX_PAGES; ++i) {
        if (pages_[i] != nullptr) {
            flush(i);
            delete pages_[i];
            pages_[i] = nullptr;
        }
    }
    if (file_stream_.is_open()) {
        file_stream_.close();
    }
}

