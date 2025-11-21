#include <iostream>
#include "queue.h"
#include "custom_memory_resource.h"
#include "complex_type.h"

int main() {
    CustomMemoryResource mr;

    Queue<int> intQueue(&mr);
    intQueue.push(10);
    intQueue.push(20);
    intQueue.push(30);

    std::cout << "Int Queue: ";
    for (int val : intQueue) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    intQueue.pop();
    intQueue.push(40);

    std::cout << "Int Queue after modify: ";
    for (int val : intQueue) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    Queue<ComplexType> complexQueue(&mr);
    complexQueue.push({1, "Item1", 1.1});
    complexQueue.push({2, "Item2", 2.2});

    std::cout << "Complex Queue front ID: " << complexQueue.front().id << std::endl;

    return 0;
}