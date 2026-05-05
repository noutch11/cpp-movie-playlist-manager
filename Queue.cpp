#ifndef QUEUE_CPP
#define QUEUE_CPP
#include <string>
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

//Templated linked list
//Note: Because the linked list is a templated class,
//      there is only ONE file (Queue.cpp)

//Templated node class
template <class T>
class Node {
public:
  Node( const T& data ); //Constructor
  T& GetData(); //Gets data from node
  void SetData( const T& data ); //Sets data in node
  Node<T>* GetNext(); //Gets next pointer
  void SetNext( Node<T>* next ); //Sets next pointer
private:
  T m_data;
  Node<T>* m_next;
};

//Overloaded constructor for Node
template <class T>
Node<T>::Node( const T& data ) {
   m_data = data;
   m_next = NULL;
}

//Returns the data from a Node
template <class T>
T& Node<T>::GetData() {
   return m_data;
}

//Sets the data in a Node
template <class T>
void Node<T>::SetData( const T& data ) {
   m_data = data;
}

//Gets the pointer to the next Node
template <class T>
Node<T>* Node<T>::GetNext() {
   return m_next;
}

//Sets the next Node
template <class T>
void Node<T>::SetNext( Node<T>* next ) {
   m_next = next;
}

template <class T>
class Queue {
 public:
  // Name: Queue() Queue from a linked list - Default Constructor
  // Desc: Used to build a new linked queue (as a linked list)
  // Preconditions: None
  // Postconditions: Creates a new queue where m_head and m_tail
  //                 point to nullptr and m_size = 0
  Queue();
  // Name: ~Queue() - Destructor
  // Desc: Used to destruct a Queue
  // Preconditions: There is a Queue
  // Postconditions: Queue is deallocated (including dynamically allocated nodes)
  //                 Can just call Clear()
 ~Queue();
  // Name: Queue (Copy Constructor)
  // Preconditions: Creates a copy of existing Queue in separate memory
  //                address (deep copy)
  //                Requires one already existing Queue
  // Postconditions: Copy of existing Queue
  Queue(const Queue&);
  // Name: operator= (Overloaded Assignment Operator)
  // Preconditions: When two Queue objects exist, sets one to equal another
  //                Requires two Queue objects
  // Postconditions: When completed, you have two Queues in
  //                 separate memory addresses with the same
  //                 number of nodes with the same values in each node
  Queue<T>& operator= (Queue&);
  // Name: PushBack
  // Preconditions: Takes in data. Creates new node. 
  //                Requires a Queue
  // Postconditions: Adds a new node to the end of the Queue.
  void PushBack(const T&);
  // Name: PopFront
  // Preconditions: Queue with at least one node. 
  // Postconditions: Removes first node in the queue and
  //                 returns the data in the first node
  T PopFront();
  // Name: Display
  // Preconditions: Outputs the queue.
  // Postconditions: Displays the data in each node of queue
  // Required (used only for queue testing)
  void Display();
  // Name: Front
  // Preconditions: Requires a Queue with at least one node
  // Postconditions: Returns whatever data is pointed at by m_head -
  //                 Does NOT remove node
  T Front();
  // Name: IsEmpty
  // Preconditions: Requires a queue
  // Postconditions: Returns if the queue is empty.
  bool IsEmpty();
  // Name: GetSize
  // Preconditions: Requires a queue
  // Postconditions: Returns m_size
  int GetSize();
  // Name: Find()
  // Preconditions: Requires a queue
  // Postconditions: Iterates and if it finds the thing, returns index, else -1
  int Find(T);
  // Name: Clear
  // Preconditions: Requires a queue
  // Postconditions: Deallocates and removes all nodes in a queue. No memory leaks
  void Clear();
  // Name: At
  // Precondition: Existing Queue
  // Postcondition: Returns object from Queue at a specific location
  // Desc: Iterates to node x and returns data from Queue
  T& At (int x);
  // Name: Swap(int)
  // Preconditions: Requires a queue
  // Postconditions: Swaps the nodes at the index with the node prior to it.
  // Example: Swap(1) would swap the node 0 with node 1 so
  //          that node 1 would now be m_head
  // Desc: Swaps two nodes by updating the pointers (not just the value)
  // Hint: Think about the special cases! Implement before Sort
  void Swap(int);
  // Name: Sort()
  // Preconditions: Requires a queue with a minimum of 2 nodes
  //                (otherwise notifies user)
  // Postconditions: Sorts the Queue (may use overloaded < or >).
  // Desc: This is used to sort anything in the Queue assuming the
  //       < or > is overloaded
  //        Uses bubble sort and Swap function above.
  //        Ensure working with queue_test before rest of project.
  // Note: Allowed to use the break command in just this function if necessary
  void Sort();
private:
  Node <T> *m_head; //Node pointer for the head
  Node <T> *m_tail; //Node pointer for the tail
  int m_size; //Number of nodes in queue
};

//**********Implement Queue Class Here***********
//**********All Functions Are Required Even If Not Used for Project**************
//**********No references to anything from Movie here*****************

// Name: Queue() Queue from a linked list - Default Constructor
// Desc: Used to build a new linked queue (as a linked list)
// Preconditions: None
// Postconditions: Creates a new queue where m_head and m_tail
//                 point to nullptr and m_size = 0
template <class T>
Queue<T>::Queue() {
   m_head = nullptr;
   m_tail = nullptr;
   m_size = 0;
}

// Name: ~Queue() - Destructor
// Desc: Used to destruct a Queue
// Preconditions: There is a Queue
// Postconditions: Queue is deallocated (including dynamically allocated nodes)
//                 Can just call Clear()
template <class T>
Queue<T>::~Queue() {
   Clear();
}

// Name: Queue (Copy Constructor)
// Preconditions: Creates a copy of existing Queue in separate memory
//                address (deep copy)
//                Requires one already existing Queue
// Postconditions: Copy of existing Queue
template <class T>
Queue<T>::Queue(const Queue<T>& copy) {
   m_head = new Node<T> (*copy.m_head);
   m_tail = new Node<T> (*copy.m_tail);

   // build the list one node at a time
   Node<T> *curr = m_head; // will reference the current node in iteration
   Node<T> *next = copy.m_head->GetNext(); // will reference what the current node's m_next should be

   // fill until the node just before the tail
   for (int i = 0; i < copy.m_size-2; i++) {
      curr->SetNext (new Node<T> (*next));
      // shift our temp pointers
      curr = next;
      next = next->GetNext();
   }
   // finally connect the tail
   curr->SetNext (m_tail);

   m_size = copy.m_size;
}

// Name: operator= (Overloaded Assignment Operator)
// Preconditions: When two Queue objects exist, sets one to equal another
//                Requires two Queue objects
// Postconditions: When completed, you have two Queues in
//                 separate memory addresses with the same
//                 number of nodes with the same values in each node
template <class T>
Queue<T>& Queue<T>::operator= (Queue& copy) {
   // protect from self-assignment
   if (this == &copy)
      return *this;

   // deallocate m_head and m_tail
   delete m_head;
   delete m_tail;
   
   // allocate new memory while copying the values
   m_head = new Node<T> (*copy.m_head);
   m_tail = new Node<T> (*copy.m_tail);

   // build the list one node at a time
   Node<T> *curr = m_head; // will reference the current node in iteration
   Node<T> *next = copy.m_head->GetNext(); // will reference what the current node's m_next should be

   // will fill until the node just before the tail
   for (int i = 0; i < copy.m_size-2; i++) {
      curr->SetNext (new Node<T> (*next));

      // shift our temp pointers
      curr = next;
      next = next->GetNext();
   }

   // finally connect the tail
   curr->SetNext (m_tail);

   m_size = copy.m_size;
   return *this;
}

// Name: PushBack
// Preconditions: Takes in data. Creates new node. 
//                Requires a Queue
// Postconditions: Adds a new node to the end of the Queue.
template <class T>
void Queue<T>::PushBack(const T& data) {
   Node<T> *newNode = new Node (data); // create new node in memory

   // special case is queue is empty
   if (GetSize() == 0) {
      // set both head and tail to point to new node
      m_head = newNode;
      m_tail = newNode;
   } else {
      // set new node as the tail
      m_tail->SetNext (newNode);
      m_tail = newNode;
   }

   m_size++;
}

// Name: PopFront
// Preconditions: Queue with at least one node. 
// Postconditions: Removes first node in the queue and
//                 returns the data in the first node
template <class T>
T Queue<T>::PopFront() {
   T data = m_head->GetData(); //get the data first so we can return it at the end

   Node<T> *temp = m_head; // temp node to store m_head then delete it
   m_head = m_head->GetNext();
   delete temp;
   temp = nullptr;

   m_size--;

   return data;
}

// Name: Display
// Preconditions: Outputs the queue.
// Postconditions: Displays the data in each node of queue
// Required (used only for queue testing)
template <class T>
void Queue<T>::Display() {
   Node<T> *curr = m_head; // current node in iteration

   for (int i = 0; i < m_size; i++) {
      cout << curr->GetData() << endl;
      curr = curr->GetNext();
   }
}
  
// Name: Front
// Preconditions: Requires a Queue with at least one node
// Postconditions: Returns whatever data is pointed at by m_head -
//                 Does NOT remove node
template <class T>
T Queue<T>::Front() {
   return m_head->GetData();
}

// Name: IsEmpty
// Preconditions: Requires a queue
// Postconditions: Returns if the queue is empty.
template <class T>
bool Queue<T>::IsEmpty() {
   return m_size == 0;
}

// Name: GetSize
// Preconditions: Requires a queue
// Postconditions: Returns m_size
template <class T>
int Queue<T>::GetSize() {
   return m_size;
}
  
// Name: Find()
// Preconditions: Requires a queue
// Postconditions: Iterates and if it finds the thing, returns index, else -1
template <class T>
int Queue<T>::Find(T data) {
   int index = 0; // the final value will be returned
   Node<T> *curr = m_head; // current node in iteration

   // iterate through the list
   while (curr !=nullptr) {
      // if there's a match, return the current index
      if (curr->GetData() == data)
         return index;
      else {
         // iterate to next node and increment index
         curr = curr->GetNext();
         index++;
      }
   }

   // this will return if the object was never found
   return -1;
}

// Name: Clear
// Preconditions: Requires a queue
// Postconditions: Deallocates and removes all nodes in a queue. No memory leaks
template <class T>
void Queue<T>::Clear() {
   Node<T> *curr = m_head;

   //iterate through whole list and destruct
    while (curr != nullptr) {
      m_head = curr; //set m_head to current node in iteration
      curr = curr->GetNext(); //move to next node
      delete m_head; //delete m_head
    }

    //reset the member variables
    m_head = nullptr;
    m_tail = nullptr;
    m_size = 0;
}

// Name: At
// Precondition: Existing Queue
// Postcondition: Returns object from Queue at a specific location
// Desc: Iterates to node x and returns data from Queue
template <class T>
T& Queue<T>::At (int x) {
   Node<T> *curr = m_head; // current node in iteration

   for (int i = 0; i < x; i++)
      curr = curr->GetNext();
   
   return curr->GetData();
}

// Name: Swap(int)
// Preconditions: Requires a queue
// Postconditions: Swaps the nodes at the index with the node prior to it.
// Example: Swap(1) would swap the node 0 with node 1 so
//          that node 1 would now be m_head
// Desc: Swaps two nodes by updating the pointers (not just the value)
// Hint: Think about the special cases! Implement before Sort
template <class T>
void Queue<T>::Swap(int x) {
   // special case: second node
   if (x == 1) {
      Node<T> *temp = m_head->GetNext(); // set temp pointer to the chosen node

      // update m_next for both nodes
      m_head->SetNext (temp->GetNext());
      temp->SetNext (m_head);

      m_head = temp; // update m_head

   }
   // special case: last node
   else if (x == m_size - 1) {
      Node<T> *prev; // will be set to the node before m_tail
      Node<T> *temp = m_head; // will be set to the node before prev

      // iterate to the node 2 spots before tail
      for (int i = 0; i < x-2; i++)
         temp = temp->GetNext();

      prev = temp->GetNext(); // the node before m_tail

      // update m_next for all 3 nodes
      prev->SetNext (nullptr);
      m_tail->SetNext (prev);
      temp->SetNext (m_tail);

      m_tail = prev; // update m_tail

   }
   // special case: middle node
   else {
      Node<T> *curr; // will be set to the chosen node
      Node<T> *prev; // will be set to the node right before the chosen node
      Node<T> *temp = m_head; // will store the node two spots before the chosen node

      // iterate to the node two spots before our chosen node
      for (int i = 0; i < x-2; i++)
         temp = temp->GetNext();

      prev = temp->GetNext(); // the node before our chosen node
      curr = prev->GetNext(); // our chosen node

      // update m_next for all 3 nodes
      prev->SetNext (curr->GetNext());
      curr->SetNext (prev);
      temp->SetNext (curr);
   }
}

// Name: Sort()
// Preconditions: Requires a queue with a minimum of 2 nodes
//                (otherwise notifies user)
// Postconditions: Sorts the Queue (may use overloaded < or >).
// Desc: This is used to sort anything in the Queue assuming the
//       < or > is overloaded
//        Uses bubble sort and Swap function above.
//        Ensure working with queue_test before rest of project.
// Note: Allowed to use the break command in just this function if necessary
template <class T>
void Queue<T>::Sort() {
   for (int i = 0; i < GetSize()-1; i++){
      Node<T> *h = m_head;
      bool swapped = false;

      for (int j = 0; j < GetSize()-i-1; j++) {
         Node<T> *curr = h; // current node in this iteration;
         Node<T> *next = curr->GetNext(); // next node in this iteration

         if (&curr->GetData() > &next->GetData()) {
            Swap (j+1);
            h = next;
            swapped = true;
         } 
         
         h = h->GetNext();

      }

      // break if swapped was never switched, meaning list is already sorted
      if (!swapped)
         break;
   }
}

#endif
