#include "include/Queue.hpp"
#include "include/ListMemoryResource.hpp"
#include <cassert>
#include <concepts>
#include <memory>
#include <type_traits>


struct Person {
    std::string name;
    int age;
    double salary;
    
    Person() : name(""), age(0), salary(0.0) {}
    Person(std::string n, int a, double s) : name(std::move(n)), age(a), salary(s) {}
    
    bool operator==(const Person& other) const {
        return name == other.name && age == other.age && salary == other.salary;
    }
};

int main() {
	ListMemoryResource memory_resource;
	Queue<int> q(5, std::pmr::polymorphic_allocator<int>(&memory_resource));

	q.push(1);
	q.push(2);
	q.push(3);
	q.push(4);
	q.push(5);
	q.pop();

	std::cout << q.size() << '\n';


    Queue<Person, std::pmr::polymorphic_allocator<Person>> person_queue(5);
    
    Person p1("Alice", 30, 50000.0);
    Person p2("Bob", 25, 45000.0);
    Person p3("Charlie", 35, 60000.0);
    
    person_queue.push(p1);
    person_queue.push(p2);
    person_queue.push(p3);
	return 0;
}

