#include <iostream>
#include <stdexcept>

template <typename T>
class List {
protected:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };
    Node* head;
    size_t size;
public:
    List() : head(nullptr), size(0) {}
    virtual ~List() { clear(); }
    virtual void push(const T& val) = 0;
    virtual T pop() = 0;
    bool isEmpty() const { return head == nullptr; }
    void clear() {
        while (head) { Node* temp = head; head = head->next; delete temp; }
        size = 0;
    }
    virtual void display() const {
        std::cout << "[";
        for (Node* curr = head; curr; curr = curr->next) {
            std::cout << curr->data << (curr->next ? ", " : "");
        }
        std::cout << "]" << std::endl;
    }
    List(const List&) = delete;
    List& operator=(const List&) = delete;
};

template <typename T>
class Stack : public List<T> {
public:
    Stack() : List<T>() {}
    void push(const T& val) override {
        typename List<T>::Node* newNode = new typename List<T>::Node(val);
        newNode->next = this->head;
        this->head = newNode;
        this->size++;
    }
    T pop() override {
        if (this->isEmpty()) throw std::runtime_error("Stack empty");
        typename List<T>::Node* temp = this->head;
        T val = temp->data;
        this->head = this->head->next;
        delete temp;
        this->size--;
        return val;
    }
    T peek() const {
        if (this->isEmpty()) throw std::runtime_error("Stack empty");
        return this->head->data;
    }
};

template <typename T>
class Queue : public List<T> {
private:
    typename List<T>::Node* tail;
public:
    Queue() : List<T>(), tail(nullptr) {}
    void push(const T& val) override {
        typename List<T>::Node* newNode = new typename List<T>::Node(val);
        if (this->isEmpty()) { this->head = tail = newNode; }
        else { tail->next = newNode; tail = newNode; }
        this->size++;
    }
    T pop() override {
        if (this->isEmpty()) throw std::runtime_error("Queue empty");
        typename List<T>::Node* temp = this->head;
        T val = temp->data;
        this->head = this->head->next;
        if (!this->head) tail = nullptr;
        delete temp;
        this->size--;
        return val;
    }
    T front() const {
        if (this->isEmpty()) throw std::runtime_error("Queue empty");
        return this->head->data;
    }
};

int main() {
    std::cout << "--- Stack Demo ---\n";
    Stack<int> s;
    s.push(10); s.push(20); s.display();
    std::cout << "Popped: " << s.pop() << ", Peek: " << s.peek() << "\n";
    s.display();
    try { s.clear(); s.pop(); }
    catch (const std::runtime_error& e) { std::cerr << "Stack Error: " << e.what() << "\n"; }

    std::cout << "\n--- Queue Demo ---\n";
    Queue<int> q;
    q.push(100); q.push(200); q.display();
    std::cout << "Popped: " << q.pop() << ", Front: " << q.front() << "\n";
    q.display();
    try { q.clear(); q.pop(); }
    catch (const std::runtime_error& e) { std::cerr << "Queue Error: " << e.what() << "\n"; }

    std::cout << "\n--- Polymorphism Demo ---\n";
    List<int>* listPtr;
    Stack<int> ps; ps.push(1); ps.push(2); listPtr = &ps;
    std::cout << "Stack via List*: "; listPtr->display();
    Queue<int> pq; pq.push(10); pq.push(20); listPtr = &pq;
    std::cout << "Queue via List*: "; listPtr->display();

    return 0;
}
