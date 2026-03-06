#include <iostream>
#include <stdexcept>

template <typename T>
class SimpleVector {
private:
    T* data;                // 指向动态分配数组的指针
    size_t current_size;    // 当前数组中的元素个数
    size_t current_capacity;// 当前数组分配的内存容量
    // 内部方法：重新分配内存空间
    void reallocate(size_t new_capacity) {
        // 1. 分配一块新的、更大的内存
        T* new_data = new T[new_capacity];

        // 2. 将旧数据拷贝到新内存中
        for (size_t i = 0; i < current_size; ++i) {
            new_data[i] = data[i];
        }

        // 3. 释放旧内存
        delete[] data;

        // 4. 更新指针和容量
        data = new_data;
        current_capacity = new_capacity;
    }
public:
    // 默认构造函数
    SimpleVector() : data(nullptr), current_size(0), current_capacity(0) {}

    // 析构函数：释放分配的内存
    ~SimpleVector() {
        delete[] data;
    }
    // 添加元素到末尾
    void push_back(const T& value) {
        // 如果当前内存已满，则需要扩容
        if (current_size == current_capacity) {
            // 如果容量为0，则初始化为1；否则容量翻倍
            size_t new_capacity = (current_capacity == 0) ? 1 : current_capacity * 2;
            reallocate(new_capacity);
        }
        // 存入新元素并增加元素计数
        data[current_size] = value;
        current_size++;
    }
    // 删除末尾元素
    void pop_back() {
        if (current_size > 0) {
            current_size--;
        }
    }
    // 获取当前元素个数
    size_t size() const {
        return current_size;
    }
    // 获取当前容量
    size_t capacity() const {
        return current_capacity;
    }
    // 重载 [] 运算符，方便像普通数组一样访问（带边界检查版本可以抛出异常）
    T& operator[](size_t index) {
        if (index >= current_size) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= current_size) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }
};
// 测试代码
int main() {
    SimpleVector<int> myVec;

    std::cout << "初始状态 -> Size: " << myVec.size() << ", Capacity: " << myVec.capacity() << "\n\n";
    // 连续添加元素，观察容量翻倍的过程
    for (int i = 1; i <= 5; ++i) {
        myVec.push_back(i * 10);
        std::cout << "添加 " << i * 10 << " -> Size: " << myVec.size() << ", Capacity: " << myVec.capacity() << "\n";
    }
    std::cout << "\n遍历数组元素:\n";
    for (size_t i = 0; i < myVec.size(); ++i) {
        std::cout << myVec[i] << " ";
    }
    std::cout << "\n";
    return 0;
}
