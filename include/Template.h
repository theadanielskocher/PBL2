#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

template <typename T>
class Node {
	public:
		T data;
		Node *next;
		Node *prev;
		
		Node (T val)
			: data(val), next(nullptr), prev(nullptr) {}	
};

template <typename T>
class DoublyLinkedList {
	private:
		Node<T> *head;
		Node<T> *tail;
		
		using compareFunc = bool (*) (const T&, const T&);
		
		static bool defaultCompare(const T& a, const T& b) {
	        return a < b;
	    }
		
		Node<T> *split (Node<T> *head) {
			Node<T> *fast = head;
			Node<T> *slow = head;
			
			while (fast != nullptr && fast->next != nullptr
							 && fast->next->next != nullptr) {
				fast = fast->next->next;
				slow = slow->next;
			}
			
			Node<T> *temp = slow->next;
			slow->next = nullptr;
			if (temp != nullptr) {
				slow->next = nullptr;
				temp->prev = nullptr;
			}
			
			return temp;
		}
		
		Node<T> *merge (Node<T> *first, Node<T> *second, compareFunc cmp) {
			if (first == nullptr) return second;
			if (second == nullptr) return first;
			
			if (cmp(first->data, second->data)) {
				first->next = merge(first->next, second, cmp);
		        if (first->next != nullptr) {
		            first->next->prev = first;
		        }
		        first->prev = nullptr;
		        return first;
			}
			else {
		        second->next = merge(first, second->next, cmp);
		        if (second->next != nullptr) {
		            second->next->prev = second;
		        }
		        second->prev = nullptr;
		        return second;
		    }
		}
		
		Node<T> *mergeSort (Node<T> *head, compareFunc cmp) {
			if (head == nullptr || head->next == nullptr) return head;
			Node<T> *second = split(head);
			
			head = mergeSort(head, cmp);
			second = mergeSort(second, cmp);
			
			return merge(head, second, cmp);
		}
		
	public:
		DoublyLinkedList()
        	: head(nullptr), tail(nullptr) {}
        
        ~DoublyLinkedList() {
        	Node<T> *current = head;
        	while (current != nullptr) {
            	Node<T> *nextNode = current->next;
            	delete current;
            	current = nextNode;
        	}
    	}
    	
    	bool insert (const T& val, Node<T> *pos = nullptr) {
    		Node<T> *newNode = new (nothrow) Node<T>(val);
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
		
		bool push_back (const T& val) {
			Node<T> *newNode = new (nothrow) Node<T>(val);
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
		
		Node<T> *find (const T& val) const {
			Node<T> *current = head;
			while (current != nullptr) {
                if (current->data == val) {
                    return current;
                }
                current = current->next;
            }
            return nullptr;
		}
		
		bool remove(Node<T> *pos) {
	        if (head == nullptr || pos == nullptr)
	            return false;
	
	        if (pos->prev != nullptr) {
	            pos->prev->next = pos->next;
	        }
	        else {
	            head = pos->next;
	        }
	
	        if (pos->next != nullptr) {
	            pos->next->prev = pos->prev;
	        }
	        else {
	            tail = pos->prev;
	        }
	        delete pos;
	        return true;
    	}
    	
    	void sort(compareFunc cmp = defaultCompare) {
    		head = mergeSort(head, cmp);
	        tail = head;
	        if (tail != nullptr) {
	            while (tail->next != nullptr)
	                tail = tail->next;
	        }
		}
		
		void display() const {
			cout << "List hien tai: ";
			Node<T> *current = head;
			while (current != nullptr) {
				cout << current->data << " <-> ";
				current = current->next;
			}
			cout << "NULL\n";
		}
		
		Node<T>* getHead() const {
	        return head;
	    }
	
	    Node<T>* getTail() const {
	        return tail;
	    }
};

#endif