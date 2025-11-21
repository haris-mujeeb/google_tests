#ifndef MYSTACK_H
#define MYSTACK_H

#include <sstream>
#include <vector>

class MyStack {
 private:
  std::vector<int> _v;

 public:
  MyStack(void);
  ~MyStack(void);
  void push(int data);
  int pop();
  std::string toString();
  bool isEmpty();
  size_t size();
  int peek();

};

#endif // MYSTACK_H