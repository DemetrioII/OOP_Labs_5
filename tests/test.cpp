#include <gtest/gtest.h>
#include "Queue.hpp"
#include "ListMemoryResource.hpp"
#include <string>
#include <vector>
#include <memory>

class QueueTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Можно добавить общую настройку если нужно
    }
    
    void TearDown() override {
        // Очистка после тестов
    }
};

// Базовые функциональные тесты
TEST_F(QueueTest, DefaultConstruction) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(10);
    
    EXPECT_TRUE(queue.empty());
    EXPECT_FALSE(queue.full());
    EXPECT_EQ(queue.size(), 0);
    EXPECT_EQ(queue.capacity(), 10);
}

TEST_F(QueueTest, PushAndPop) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(5);
    
    queue.push(1);
    queue.push(2);
    queue.push(3);
    
    EXPECT_EQ(queue.size(), 3);
    EXPECT_EQ(queue.front(), 1);
    EXPECT_EQ(queue.back(), 3);
    
    queue.pop();
    EXPECT_EQ(queue.front(), 2);
    EXPECT_EQ(queue.size(), 2);
}

TEST_F(QueueTest, CircularBehavior) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(3);
    
    // Заполняем очередь
    queue.push(1);
    queue.push(2);
    queue.push(3);
    EXPECT_TRUE(queue.full());
    
    // Освобождаем место и добавляем новые элементы
    queue.pop(); // убираем 1
    queue.push(4); // добавляем 4
    
    EXPECT_EQ(queue.front(), 2);
    EXPECT_EQ(queue.back(), 4);
    
    queue.pop(); // убираем 2
    queue.push(5); // добавляем 5
    
    EXPECT_EQ(queue.front(), 3);
    EXPECT_EQ(queue.back(), 5);
}

TEST_F(QueueTest, MoveSemantics) {
    Queue<std::string, std::pmr::polymorphic_allocator<std::string>> queue(3);
    
    std::string str1 = "Hello";
    std::string str2 = "World";
    
    queue.push(std::move(str1));
    queue.push(std::move(str2));
    
    EXPECT_TRUE(str1.empty()); // Проверяем, что объект был перемещен
    EXPECT_TRUE(str2.empty());
    
    EXPECT_EQ(queue.front(), "Hello");
    queue.pop();
    EXPECT_EQ(queue.front(), "World");
}

TEST_F(QueueTest, CopySemantics) {
    Queue<std::string, std::pmr::polymorphic_allocator<std::string>> queue(3);
    
    std::string str1 = "Hello";
    std::string str2 = "World";
    
    queue.push(str1); // копирование
    queue.push(str2); // копирование
    
    EXPECT_FALSE(str1.empty()); // Исходные строки не должны быть пустыми
    EXPECT_FALSE(str2.empty());
    
    EXPECT_EQ(queue.front(), "Hello");
    queue.pop();
    EXPECT_EQ(queue.front(), "World");
}

// Тесты исключений
TEST_F(QueueTest, Exceptions) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(2);
    
    queue.push(1);
    queue.push(2);
    
    // Переполнение
    EXPECT_THROW(queue.push(3), std::runtime_error);
    
    queue.pop();
    queue.pop();
    
    // Пустая очередь
    EXPECT_THROW(queue.pop(), std::runtime_error);
    EXPECT_THROW(queue.front(), std::runtime_error);
    EXPECT_THROW(queue.back(), std::runtime_error);
}

// Тесты итераторов
TEST_F(QueueTest, IteratorBasic) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(5);
    
    queue.push(1);
    queue.push(2);
    queue.push(3);
    
    std::vector<int> result;
    for (auto it = queue.begin(); it != queue.end(); ++it) {
        result.push_back(*it);
    }
    
    EXPECT_EQ(result, std::vector<int>({1, 2, 3}));
}

TEST_F(QueueTest, IteratorRangeBasedFor) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(5);
    
    queue.push(10);
    queue.push(20);
    queue.push(30);
    
    std::vector<int> result;
    for (int value : queue) {
        result.push_back(value);
    }
    
    EXPECT_EQ(result, std::vector<int>({10, 20, 30}));
}

TEST_F(QueueTest, IteratorCircular) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(3);
    
    queue.push(1);
    queue.push(2);
    queue.push(3);
    queue.pop();
    queue.push(4); // Теперь: [4, 2, 3], front на 2
    
    std::vector<int> result;
    for (int value : queue) {
        result.push_back(value);
    }
    
    EXPECT_EQ(result, std::vector<int>({2, 3, 4}));
}

TEST_F(QueueTest, ConstIterator) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(3);
    const Queue<int, std::pmr::polymorphic_allocator<int>>& const_queue = queue;
    
    queue.push(1);
    queue.push(2);
    
    std::vector<int> result;
    for (auto it = const_queue.cbegin(); it != const_queue.cend(); ++it) {
        result.push_back(*it);
    }
    
    EXPECT_EQ(result, std::vector<int>({1, 2}));
}

TEST_F(QueueTest, IteratorEquality) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(3);
    
    queue.push(1);
    queue.push(2);
    
    auto it1 = queue.begin();
    auto it2 = queue.begin();
    
    EXPECT_TRUE(it1 == it2);
    EXPECT_FALSE(it1 != it2);
    
    ++it1;
    EXPECT_FALSE(it1 == it2);
    EXPECT_TRUE(it1 != it2);
}

// Тесты с аллокатором
TEST_F(QueueTest, CustomMemoryResource) {
    ListMemoryResource memory_resource;
    std::pmr::polymorphic_allocator<int> allocator(&memory_resource);
    
    {
        Queue<int, std::pmr::polymorphic_allocator<int>> queue(5, allocator);
        
        for (int i = 0; i < 5; ++i) {
            queue.push(i * 10);
        }
        
        EXPECT_EQ(queue.get_allocator(), allocator);
        
        // Проверяем, что все операции работают корректно
        std::vector<int> expected = {0, 10, 20, 30, 40};
        std::vector<int> actual;
        for (int value : queue) {
            actual.push_back(value);
        }
        EXPECT_EQ(actual, expected);
    }
}

// Стресс-тесты
TEST_F(QueueTest, StressTest) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(1000);
    
    // Множественные операции push/pop
    for (int i = 0; i < 10000; ++i) {
        if (i % 3 != 0 && !queue.full()) {
            queue.push(i);
        } else if (!queue.empty()) {
            queue.pop();
        }
    }
    
    EXPECT_FALSE(queue.empty());
}

// Тесты с разными типами данных
TEST_F(QueueTest, StringQueue) {
    Queue<std::string, std::pmr::polymorphic_allocator<std::string>> queue(3);
    
    queue.push("first");
    queue.push("second");
    queue.push("third");
    
    EXPECT_EQ(queue.front(), "first");
    EXPECT_EQ(queue.back(), "third");
    
    queue.pop();
    EXPECT_EQ(queue.front(), "second");
}

TEST_F(QueueTest, DoubleQueue) {
    Queue<double, std::pmr::polymorphic_allocator<double>> queue(4);
    
    queue.push(1.1);
    queue.push(2.2);
    queue.push(3.3);
    
    EXPECT_DOUBLE_EQ(queue.front(), 1.1);
    EXPECT_DOUBLE_EQ(queue.back(), 3.3);
}

TEST_F(QueueTest, VectorQueue) {
    Queue<std::vector<int>, std::pmr::polymorphic_allocator<std::vector<int>>> queue(2);
    
    queue.push({1, 2, 3});
    queue.push({4, 5});
    
    EXPECT_EQ(queue.front().size(), 3);
    EXPECT_EQ(queue.back().size(), 2);
    EXPECT_EQ(queue.front()[0], 1);
    EXPECT_EQ(queue.back()[1], 5);
}

// Тесты на граничные случаи
TEST_F(QueueTest, CapacityOne) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(1);
    
    queue.push(42);
    EXPECT_TRUE(queue.full());
    EXPECT_EQ(queue.front(), 42);
    EXPECT_EQ(queue.back(), 42);
    
    queue.pop();
    EXPECT_TRUE(queue.empty());
    
    // Повторное добавление
    queue.push(100);
    EXPECT_EQ(queue.front(), 100);
}

TEST_F(QueueTest, EmptyQueueOperations) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(5);
    
    EXPECT_TRUE(queue.empty());
    EXPECT_FALSE(queue.full());
    EXPECT_EQ(queue.size(), 0);
    
    // Итераторы пустой очереди
    EXPECT_EQ(queue.begin(), queue.end());
}

TEST_F(QueueTest, FullQueueOperations) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(2);
    
    queue.push(1);
    queue.push(2);
    
    EXPECT_TRUE(queue.full());
    EXPECT_FALSE(queue.empty());
    EXPECT_EQ(queue.size(), 2);
    
    // Проверка front/back
    EXPECT_EQ(queue.front(), 1);
    EXPECT_EQ(queue.back(), 2);
}

// Тесты последовательности операций
TEST_F(QueueTest, ComplexSequence) {
    Queue<int, std::pmr::polymorphic_allocator<int>> queue(4);
    
    // Серия операций
    queue.push(1);
    queue.push(2);
    queue.pop();
    queue.push(3);
    queue.push(4);
    queue.pop();
    queue.push(5);
    queue.push(6);
    
    EXPECT_EQ(queue.size(), 4);
    
    std::vector<int> result;
    for (int value : queue) {
        result.push_back(value);
    }
    
    EXPECT_EQ(result, std::vector<int>({3, 4, 5, 6}));
}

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

// Структура с динамической памятью
struct DynamicData {
    std::unique_ptr<int[]> data;
    size_t size;
    
    DynamicData() : size(0) {}
    DynamicData(size_t s) : data(std::make_unique<int[]>(s)), size(s) {
        for (size_t i = 0; i < size; ++i) {
            data[i] = static_cast<int>(i * 10);
        }
    }
    
    // Конструктор копирования
    DynamicData(const DynamicData& other) : size(other.size) {
        if (other.data) {
            data = std::make_unique<int[]>(size);
            for (size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
    }
    
    // Оператор присваивания
    DynamicData& operator=(const DynamicData& other) {
        if (this != &other) {
            size = other.size;
            if (other.data) {
                data = std::make_unique<int[]>(size);
                for (size_t i = 0; i < size; ++i) {
                    data[i] = other.data[i];
                }
            } else {
                data.reset();
            }
        }
        return *this;
    }
    
    // Конструктор перемещения
    DynamicData(DynamicData&& other) noexcept = default;
    
    // Оператор перемещения
    DynamicData& operator=(DynamicData&& other) noexcept = default;
};

// Структура с вложенными структурами
struct Company {
    std::string company_name;
    Person ceo;
    std::vector<Person> employees;
    
    Company() = default;
    Company(std::string name, Person c, std::vector<Person> emps) 
        : company_name(std::move(name)), ceo(std::move(c)), employees(std::move(emps)) {}
};

// ТЕСТЫ С КАСТОМНЫМИ СТРУКТУРАМИ

TEST_F(QueueTest, SimpleStruct) {
    Queue<Person, std::pmr::polymorphic_allocator<Person>> person_queue(5);
    
    Person p1("Alice", 30, 50000.0);
    Person p2("Bob", 25, 45000.0);
    Person p3("Charlie", 35, 60000.0);
    
    person_queue.push(p1);
    person_queue.push(p2);
    person_queue.push(p3);
    
    EXPECT_EQ(person_queue.size(), 3);
    EXPECT_EQ(p1, person_queue.front());
    EXPECT_EQ(person_queue.back(), p3);
    
    person_queue.pop();
    EXPECT_EQ(person_queue.front(), p2);
}

TEST_F(QueueTest, SimpleStructMoveSemantics) {
    Queue<Person, std::pmr::polymorphic_allocator<Person>> person_queue(3);
    
    person_queue.push(Person("David", 28, 48000.0)); // временный объект
    person_queue.push(Person("Eve", 32, 52000.0));
    
    Person frank("Frank", 40, 70000.0);
    person_queue.push(std::move(frank)); // перемещение
    
    EXPECT_EQ(person_queue.size(), 3);
    EXPECT_EQ(person_queue.front().name, "David");
    EXPECT_EQ(person_queue.back().name, "Frank");
}

TEST_F(QueueTest, StructWithDynamicMemory) {
    Queue<DynamicData, std::pmr::polymorphic_allocator<DynamicData>> data_queue(3);
    
    DynamicData d1(5);
    DynamicData d2(3);
    
    data_queue.push(d1); // копирование
    data_queue.push(std::move(d2)); // перемещение
    data_queue.push(DynamicData(2)); // временный объект
    
    EXPECT_EQ(data_queue.size(), 3);
    EXPECT_NE(data_queue.front().data, nullptr);
    EXPECT_EQ(data_queue.front().size, 5);
    
    // Проверяем данные
    for (size_t i = 0; i < data_queue.front().size; ++i) {
        EXPECT_EQ(data_queue.front().data[i], static_cast<int>(i * 10));
    }
}

TEST_F(QueueTest, ComplexNestedStruct) {
    Queue<Company, std::pmr::polymorphic_allocator<Company>> company_queue(2);
    
    Person ceo("John CEO", 45, 200000.0);
    std::vector<Person> employees = {
        Person("Alice Dev", 30, 80000.0),
        Person("Bob Manager", 35, 120000.0)
    };
    
    Company company1("Tech Corp", ceo, employees);
    Company company2("Startup Inc", Person("Sarah Founder", 29, 150000.0), {});
    
    company_queue.push(company1);
    company_queue.push(company2);
    
    EXPECT_EQ(company_queue.size(), 2);
    EXPECT_EQ(company_queue.front().company_name, "Tech Corp");
    EXPECT_EQ(company_queue.front().ceo.name, "John CEO");
    EXPECT_EQ(company_queue.front().employees.size(), 2);
    EXPECT_EQ(company_queue.back().company_name, "Startup Inc");
}

TEST_F(QueueTest, StructWithStringsAndVectors) {
    struct Project {
        std::string name;
        std::vector<std::string> team_members;
        double budget;
        
        Project() : budget(0.0) {}
        Project(std::string n, std::vector<std::string> team, double b) 
            : name(std::move(n)), team_members(std::move(team)), budget(b) {}
    };
    
    Queue<Project, std::pmr::polymorphic_allocator<Project>> project_queue(4);
    
    Project p1("Web Platform", {"Alice", "Bob", "Charlie"}, 50000.0);
    Project p2("Mobile App", {"David", "Eve"}, 30000.0);
    
    project_queue.push(p1);
    project_queue.push(p2);
    project_queue.push(Project("AI Research", {"Frank", "Grace", "Henry", "Ivan"}, 100000.0));
    
    EXPECT_EQ(project_queue.size(), 3);
    EXPECT_EQ(project_queue.front().name, "Web Platform");
    EXPECT_EQ(project_queue.front().team_members.size(), 3);
    EXPECT_EQ(project_queue.back().team_members.size(), 4);
    
    project_queue.pop();
    EXPECT_EQ(project_queue.front().name, "Mobile App");
    EXPECT_EQ(project_queue.front().team_members[0], "David");
}

TEST_F(QueueTest, StructWithPointers) {
    struct Node {
        int id;
        std::string data;
        Node* next;
        
		Node() = default;
        Node(int i, std::string d, Node* n = nullptr) 
            : id(i), data(std::move(d)), next(n) {}
    };
    
    Queue<Node, std::pmr::polymorphic_allocator<Node>> node_queue(3);
    
    Node n1(1, "First");
    Node n2(2, "Second", &n1);
    Node n3(3, "Third", &n2);
    
    node_queue.push(n1);
    node_queue.push(n2);
    node_queue.push(n3);
    
    EXPECT_EQ(node_queue.size(), 3);
    EXPECT_EQ(node_queue.front().id, 1);
    EXPECT_EQ(node_queue.back().id, 3);
    EXPECT_EQ(node_queue.back().next, &n2); // указатели сохраняются
}

TEST_F(QueueTest, MixedStructOperations) {
    struct SensorData {
        std::string sensor_id;
        std::vector<double> readings;
        long timestamp;

		SensorData() = default;
        
        SensorData(std::string id, std::vector<double> reads, long ts)
            : sensor_id(std::move(id)), readings(std::move(reads)), timestamp(ts) {}
    };
    
    Queue<SensorData, std::pmr::polymorphic_allocator<SensorData>> sensor_queue(5);
    
    // Добавляем различные данные датчиков
    sensor_queue.push(SensorData("temp_1", {20.5, 21.0, 20.8}, 1234567890));
    sensor_queue.push(SensorData("pressure_1", {1013.25, 1013.30}, 1234567891));
    sensor_queue.push(SensorData("humidity_1", {45.5, 46.0, 45.8, 45.9}, 1234567892));
    
    // Проверяем операции
    EXPECT_EQ(sensor_queue.size(), 3);
    EXPECT_EQ(sensor_queue.front().sensor_id, "temp_1");
    EXPECT_EQ(sensor_queue.front().readings.size(), 3);
    EXPECT_DOUBLE_EQ(sensor_queue.front().readings[0], 20.5);
    
    // Круговое поведение с структурами
    sensor_queue.pop();
    sensor_queue.push(SensorData("temp_2", {19.5, 19.8}, 1234567893));
    
    EXPECT_EQ(sensor_queue.size(), 3);
    EXPECT_EQ(sensor_queue.front().sensor_id, "pressure_1");
    EXPECT_EQ(sensor_queue.back().sensor_id, "temp_2");
}

TEST_F(QueueTest, StructWithCustomMemoryResource) {
    ListMemoryResource memory_resource;
    std::pmr::polymorphic_allocator<Person> allocator(&memory_resource);
    
    Queue<Person, std::pmr::polymorphic_allocator<Person>> person_queue(10, allocator);
    
    // Добавляем несколько структур Person
    for (int i = 0; i < 5; ++i) {
        person_queue.push(Person("Person_" + std::to_string(i), 20 + i, 40000.0 + i * 1000));
    }
    
    EXPECT_EQ(person_queue.size(), 5);
    EXPECT_EQ(person_queue.get_allocator(), allocator);
    
    // Проверяем итераторы со структурами
    std::vector<Person> persons;
    for (const auto& person : person_queue) {
        persons.push_back(person);
    }
    
    EXPECT_EQ(persons.size(), 5);
    EXPECT_EQ(persons[0].name, "Person_0");
    EXPECT_EQ(persons[4].name, "Person_4");
}

TEST_F(QueueTest, LargeStructQueue) {
    struct BigStruct {
        double data[100];
        std::string description;
        
        BigStruct() {
            for (int i = 0; i < 100; ++i) {
                data[i] = i * 1.5;
            }
        }
        
        BigStruct(std::string desc) : description(std::move(desc)) {
            for (int i = 0; i < 100; ++i) {
                data[i] = i * 2.0;
            }
        }
    };
    
    Queue<BigStruct, std::pmr::polymorphic_allocator<BigStruct>> big_queue(3);
    
    big_queue.push(BigStruct("First"));
    big_queue.push(BigStruct("Second"));
    big_queue.push(BigStruct("Third"));
    
    EXPECT_EQ(big_queue.size(), 3);
    EXPECT_EQ(big_queue.front().description, "First");
    EXPECT_EQ(big_queue.back().description, "Third");
    
    // Проверяем данные в массиве
    EXPECT_DOUBLE_EQ(big_queue.front().data[0], 0.0);
    EXPECT_DOUBLE_EQ(big_queue.front().data[99], 99 * 2.0);
}

// Базовые тесты с исправленными именами
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
