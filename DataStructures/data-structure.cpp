#include<iostream>
using namespace std;

class Node {
	public:
		int data;
		Node *next;
		Node *prev;
		
		Node (int val) : data(val), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList {
	private:
		Node *head;
		Node *tail;
		
		Node *split (Node *head) {
			Node *fast = head;
			Node *slow = head;
			
			while (fast != nullptr && fast->next != nullptr
							 && fast->next->next != nullptr) {
				fast = fast->next->next;
				slow = slow->next;
			}
			
			Node *temp = slow->next;
			slow->next = nullptr;
			if (temp != nullptr) {
				slow->next = nullptr;
				temp->prev = nullptr;
			}
			
			return temp;
		}
		
		Node *merge (Node *first, Node *second) {
			if (first == nullptr) return second;
			if (second == nullptr) return first;
			
			if (first->data < second->data) {
				first->next = merge(first->next, second);
		        if (first->next != nullptr) {
		            first->next->prev = first;
		        }
		        first->prev = nullptr;
		        return first;
			}
			else {
		        second->next = merge(first, second->next);
		        if (second->next != nullptr) {
		            second->next->prev = second;
		        }
		        second->prev = nullptr;
		        return second;
		    }
		}
		
		Node *mergeSort (Node *head) {
			if (head == nullptr || head->next == nullptr) return head;
			Node *second = split(head);
			
			head = mergeSort(head);
			second = mergeSort(second);
			
			Node *current = head;
			
			while (current->next != nullptr) {
				current = current->next;
			}
			tail = current;
			
			return merge(head, second);
		}
	
	public:
		DoublyLinkedList() : head(nullptr) {}
		
		~DoublyLinkedList() {
        	Node* current = head;
        	while (current != nullptr) {
            	Node* nextNode = current->next;
            	delete current;
            	current = nextNode;
        	}
    	}
    	
    	
    	bool insert (int val, Node *pos = nullptr) {
    		Node *newNode = new (nothrow) Node(val);
    		if (newNode == nullptr) return false;
    		
    		if (head == nullptr || pos == nullptr) {
    			newNode->next = head;
    			newNode->prev = nullptr;
    			if (head != nullptr) {
    				head->prev = newNode;
				} else {
					tail = newNode;
				}
				head = newNode;
			} else {
				newNode->next = pos->next;
				newNode->prev = pos;
				if (pos->next != nullptr) {
					pos->next->prev = newNode;
				} else {
					tail = newNode;
				}
				pos->next = newNode;
			}
			return true;
		}
		
		bool push_back (int val) {
			Node* newNode = new (nothrow) Node(val);
	        if (newNode == nullptr) return false;
	
	        if (head == nullptr) {
	            head = tail = newNode;
	        } else {
	            tail->next = newNode;
	            newNode->prev = tail;
	            tail = newNode;
	        }
	        return true;
		}
		
		void display() const {
			Node *current = head;
			while (current != nullptr) {
				cout << current->data << "<->";
				current = current->next;
			}
			cout << "NULL\n";
		}
		
		Node *find (int val) const {
			Node *current = head;
			while (current != nullptr) {
                if (current->data == val) {
                    return current;
                }
                current = current->next;
            }
            return nullptr;
		}
		
		bool remove (Node *pos) {
			if (head == nullptr || pos == nullptr) return false;
			if (pos->prev != nullptr)
				pos->prev->next = pos->next;
			else
				tail = pos->prev;
			if (pos->next != nullptr)
				pos->next->prev = pos->prev;
			else
				tail = pos->next;
			if (pos == head) {
				if (pos == tail)
					head = tail = nullptr;
				else head = pos->next;
			}
			delete pos;
			return true;
		}

		void sort () {
			head = mergeSort(head);
		}
};

int main() {
	DoublyLinkedList list;
	list.insert(30);
	list.insert(20);
	list.insert(10);
	list.display();
	
	Node *p = list.find(20);
	if (p != nullptr) {
		list.insert(40, p);
	}
	cout << "List sau khi chen so 40 vao day: ";
	list.display();
	list.push_back(18);
	list.display();
	
	list.sort();
	list.display();
	
	return 0;
}
