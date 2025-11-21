
#include "MyStack.h"
#include <sstream>
#include <stdexcept> // Required for std::runtime_error

MyStack::MyStack(void)
{
}


MyStack::~MyStack(void)
{
}

void MyStack::push(int data) {
	this->_v.push_back(data);
}

int MyStack::pop() {
    if (isEmpty()) {
        throw std::runtime_error("Pop from empty stack");
    }
	int ret = _v.back();
	_v.pop_back();
	return ret;
}

std::string MyStack::toString() {
	std::string ret = "";
	std::stringstream sm;
	for (int i=0; i<_v.size(); i++) {
		sm << _v[i] << " ";
	}
	return sm.str();
}

bool MyStack::isEmpty() {
    return _v.empty();
}

size_t MyStack::size() {
    return _v.size();
}

int MyStack::peek() {
    if (isEmpty()) {
        throw std::runtime_error("Peek from empty stack");
    }
    return _v.back();
}