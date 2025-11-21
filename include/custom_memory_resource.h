#pragma once
#include <memory_resource>
#include <vector>
#include <cstddef>

class CustomMemoryResource : public std::pmr::memory_resource {
private:
    struct BlockInfo {
        void* ptr;
        size_t size;
        size_t alignment;
        bool is_free;
    };

    std::vector<BlockInfo> blocks;

public:
    CustomMemoryResource() = default;

    ~CustomMemoryResource();

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* p, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
};