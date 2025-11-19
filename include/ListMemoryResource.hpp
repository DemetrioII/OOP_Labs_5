#pragma once
#include <memory>
#include <memory_resource>
#include <list>
#include <iostream>
#include <utility>
#include <algorithm>

class ListMemoryResource : public std::pmr::memory_resource {
	struct block_info {
		void* ptr;
		std::size_t size;
		std::size_t alignment;

		block_info(void* p, std::size_t s, std::size_t a) : ptr(p), size(s), alignment(a) {}
	};

	std::list<block_info> allocated_blocks;
	std::list<block_info> free_blocks;

	std::size_t total_allocated = 0;
	std::size_t total_deallocated = 0;
	std::size_t total_reuse = 0;
public:
	ListMemoryResource() = default;

	~ListMemoryResource() override {
		for (const block_info& block : allocated_blocks) {
			::operator delete(block.ptr, std::align_val_t(block.alignment));
		}

		for (const block_info& block : free_blocks) {
			::operator delete(block.ptr, std::align_val_t(block.alignment));
		}

	}

private:
	void *do_allocate(std::size_t bytes, std::size_t alignment) override {
		auto it = free_blocks.begin();
		while (it != free_blocks.end()) {
			if (it->size >= bytes && it->alignment == alignment) {
				void* ptr = it->ptr;

				free_blocks.erase(it);
				allocated_blocks.emplace_back(ptr, bytes, alignment);
				++total_reuse;
				total_allocated += bytes;
				return ptr;
			}
			++it;
		}

		void* ptr = ::operator new(bytes, std::align_val_t(alignment));
		allocated_blocks.emplace_back(ptr, bytes, alignment);
		total_allocated += bytes;


		return ptr;
	}

	void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) override {
		auto it = std::find_if(allocated_blocks.begin(), allocated_blocks.end(),
				[p](const block_info& block) { return block.ptr == p; });

		if (it != allocated_blocks.end()) {
			free_blocks.emplace_back(p, bytes, alignment);
			allocated_blocks.erase(it);
			total_deallocated += bytes;

		} else {
			std::cout << "Block not found in allocated: " << p << "\n";
		}
	}

	bool do_is_equal(const memory_resource& other) const noexcept override {
		return this == &other;
	}
};
