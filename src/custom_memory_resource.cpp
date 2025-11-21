#include "custom_memory_resource.h"
#include <algorithm>
#include <new>
#include <iostream>

CustomMemoryResource::~CustomMemoryResource() {
    for (const auto& block : blocks) {
        ::operator delete(block.ptr, std::align_val_t(block.alignment));
    }
    blocks.clear();
}

void* CustomMemoryResource::do_allocate(size_t bytes, size_t alignment) {
    for (auto& block : blocks) {
        if (block.is_free && block.size >= bytes && block.alignment == alignment) {
            block.is_free = false;
            return block.ptr;
        }
    }

    void* ptr = ::operator new(bytes, std::align_val_t(alignment));

    blocks.push_back({ptr, bytes, alignment, false});

    return ptr;
}

void CustomMemoryResource::do_deallocate(void* p, size_t bytes, size_t alignment) {
    auto it = std::find_if(blocks.begin(), blocks.end(), [p](const BlockInfo& b) {
        return b.ptr == p;
    });

    if (it != blocks.end()) {
        it->is_free = true;
    }
}

bool CustomMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
return this == &other;
}