#include "ListMemoryResource.hpp"

template<class T, class allocator_type = std::pmr::polymorphic_allocator<T>> 
requires std::is_constructible_v<T> && std::is_same_v<allocator_type, std::pmr::polymorphic_allocator<T>>
class Queue {
private:
	struct PolymorphicDeleter {
		void operator()(T* ptr) const {

		}
	};

	allocator_type polymorphic_allocator;
	std::unique_ptr<T[], PolymorphicDeleter> data_pointer;
	std::size_t queue_size;
	std::size_t queue_capacity;
	std::size_t front_index;
	std::size_t back_index;

public:
	Queue(std::size_t capacity, std::pmr::polymorphic_allocator<T> alloc = {})
		: polymorphic_allocator(alloc), 
		queue_capacity(capacity), 
		queue_size(0),
		front_index(0),
		back_index(0) {

			T* raw_pointer = polymorphic_allocator.allocate(queue_capacity);

			if (!raw_pointer) {
				throw std::bad_alloc();
			}

			for (std::size_t i = 0; i < queue_capacity; ++i) {
				polymorphic_allocator.construct(raw_pointer + i);
			}

			data_pointer = std::unique_ptr<T[], PolymorphicDeleter>(raw_pointer);
	}

	template<class U>
	class Iterator {
private:
		U* current;
		U* data_start;
		std::size_t current_index;
		std::size_t queue_size;
		std::size_t front_index;
		std::size_t capacity;

		std::size_t steps;
public:
		using value_type = U;
		using difference_type = std::ptrdiff_t;
		using pointer = U*;
		using reference = U&;
		using iterator_category = std::forward_iterator_tag;

		Iterator(U* data, std::size_t index, std::size_t size,
				std::size_t front, std::size_t capacity, std::size_t _steps = 0) :
			current(data + index), data_start(data), current_index(index),
			queue_size(size), front_index(front), capacity(capacity), steps(_steps) {}

		reference operator*() const {
			return *current;
		}

		pointer operator->() const {
			return current;
		}

		Iterator& operator++() {
			current_index = (current_index + 1) % capacity;
			current = data_start + current_index;
			++steps;
			return *this;
		}

		Iterator operator++(int) {
			Iterator temp = *this;
			++(*this);
			++steps;
			return temp;
		}

		bool operator==(const Iterator& other) const {
			return current == other.current && steps == other.steps;
		}

		bool operator!=(const Iterator& other) const {
			return !(*this == other);
		}
	};

	void push(const T& value) {
		if (queue_size >= queue_capacity) {
			throw std::runtime_error("Queue is full");
		}

		data_pointer.get()[back_index] = value;
		back_index = (back_index + 1) % queue_capacity;
		++queue_size;

	}


	void push(T&& value) {
		if (queue_size >= queue_capacity) {
			throw std::runtime_error("Queue is full");
		}

		data_pointer.get()[back_index] = std::move(value);
		back_index = (back_index + 1) % queue_capacity;
		++queue_size;

		// std::cout << "Pushed: " << value << ", size: " << queue_size << "\n"; 
	}

	void pop() {
		if (empty()) {
			throw std::runtime_error("Queue is empty");
		}

		front_index = (front_index + 1) % queue_capacity;
		--queue_size;
	}

	T& front() {
		if (empty()) {
			throw std::runtime_error("Queue is empty");
		}

		return data_pointer.get()[front_index];
	}

	const T& front() const {
		if (empty()) {
			throw std::runtime_error("Queue is empty");
		}
		return data_pointer.get()[front_index];
	}

	T& back() {
		if (empty()) {
			throw std::runtime_error("Queue is empty");
		}
		std::size_t last_index = (back_index == 0) ? queue_capacity - 1 : back_index - 1;
		return data_pointer.get()[last_index];
	}

	const T& back() const {
		if (empty()) {
			throw std::runtime_error("Queue is empty");
		}
		std::size_t last_index = (back_index == 0) ? queue_capacity - 1 : back_index - 1;
		return data_pointer.get()[last_index];
	}

	bool empty() const { return queue_size == 0; }
	bool full() const { return queue_size == queue_capacity; }
	std::size_t size() const { return queue_size; }
	std::size_t capacity() const { return queue_capacity; }

	using iterator = Iterator<T>;
	using const_iterator = Iterator<const T>;

	iterator begin() {
		return Iterator(data_pointer.get(), front_index, queue_size, front_index, queue_capacity, 0);
	}

	iterator end() {
		return Iterator(data_pointer.get(), (front_index + queue_size) % queue_capacity, queue_size, front_index, queue_capacity, queue_size);
	}

	const_iterator begin() const {
		return const_iterator(data_pointer.get(), front_index, queue_size, front_index, queue_capacity, 0);
	}

	const_iterator end() const {
		return const_iterator(data_pointer.get(), (front_index + queue_size) % queue_capacity, queue_size, front_index, queue_capacity, queue_size);
	}

	const_iterator cbegin() const { 
		return begin();
	}

	const_iterator cend() const {
		return end();
	}
	
	std::pmr::polymorphic_allocator<T> get_allocator() const {
		return polymorphic_allocator;
	}

	~Queue() {
		for (std::size_t i = 0; i < queue_capacity; ++i) {
			polymorphic_allocator.destroy(data_pointer.get() + i);
		}

		std::cout << "Queue destroyed\n";
	}
};

