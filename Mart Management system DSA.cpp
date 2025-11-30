#include <iostream>
using namespace std;

class Product {
private:
    int id, stock;
    string name;
    float price;

public:    

    Product() {
        this->id = 0;
        this->name = " ";
        this->stock = 0;
        this->price = 0.0;
    }
    
    Product(int id, string name, int stock, float price) {
        this->id = id;
        this->name = name;
        this->stock = stock;
        this->price = price;
    }
    
    void setName(string name) {
        this->name = name;
    }
    
    string getName() {
        return name;
    }
    
    void setID(int ID) {
        this->id = ID;
    }
    
    int getID() {
        return id;
    }
    
    void setStock(int stock) {
        this->stock = stock;
    }
    
    int getStock() {
        return stock;
    }
    
    void setPrice(float price) {
        this->price = price;
    }
    
    float getPrice() {
        return price;
    }
};

class Employee {
private:
    int id;
    string name, position;
    float salary;

public:   

    Employee() {
        this->id = 0;
        this->name = " ";
        this->position = " ";
        this->salary = 0.0;
    }
	 
    Employee(int id, string name, string position, float salary) {
        this->id = id;
        this->name = name;
        this->position = position;
        this->salary = salary;
    }
    
    void setName(string name) {
        this->name = name;
    }
    
    string getName() {
        return name;
    }
    
    void setID(int ID) {
        this->id = ID;
    }
    
    int getID() {
        return id;
    }
    
    void setPosition(string position) {
        this->position = position;
    }
    
    string getPosition() {
        return position;
    }
    
    void setSalary(float salary) {
        this->salary = salary;
    }
    
    float getSalary() {
        return salary;
    }
};


class Node {
public:
    Product product;
    Node* next;
    Node* prev;

    // Parameterized constructor for Node
    Node(Product p) : product(p), next(NULL), prev(NULL) {}
};

class NodeE{
public:
    Employee employee;
    NodeE* next;
    NodeE* prev;

    // Parameterized constructor for Node
    NodeE(Employee e) : employee(e), next(NULL), prev(NULL) {}
};

class Queue {
private:
    Node* front;
    Node* rear;

public:
    Queue() {
        front = rear = NULL;
    }

    bool isEmpty() {
        return front == NULL;
    }

    void enqueue(Product p) {
        Node* newNode = new Node(p);
        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        Node* temp = front;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
    }

    void displayQueue() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        Node* temp = front;
        while (temp != NULL) {
            cout << "Product ID: " << temp->product.getID() << ", ";
            cout << "Name  : " << temp->product.getName() << ", ";
            cout << "Stock : " << temp->product.getStock() << ", ";
            cout << "Price : $" << temp->product.getPrice() << endl;
            temp = temp->next;
        }
    }
};

class MartManagement {
	
	public:
    Queue productQueue;

    void addProductToQueue(Product p) {
        productQueue.enqueue(p);
    }

    void removeProductFromQueue() {
        productQueue.dequeue();
    }

    void displayQueue() {
        productQueue.displayQueue();
    }
    
public:
    void addProduct(Node* &head, Product p) {
        Node* newNode = new Node(p);
        Node* tail = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
            return;
        }

        // Traverse to the last node
        tail = head;
        while (tail->next != NULL) {
            tail = tail->next;
        }

        tail->next = newNode;
        newNode->prev = tail;
    }
    
    void deleteProduct(Node* &head, int key) {
        Node* temp = head;

        // If the list is empty
        if (head == NULL) {
            cout << "List is empty!" << endl;
            return;
        }

        // Case 1: The product to be deleted is the head node
        if (temp != NULL && temp->product.getID() == key) {
            head = temp->next;  // Change head to the next node
            if (head != NULL) {
                head->prev = NULL; // Set previous of new head to NULL
            }
            delete temp;  // Delete the head node
            return;
        }

        // Case 2: Search for the product and delete it
        while (temp != NULL) {
            if (temp->product.getID() == key) {
                if (temp->next != NULL) {
                    temp->next->prev = temp->prev; // Set next node's prev to current node's prev
                }
                if (temp->prev != NULL) {
                    temp->prev->next = temp->next; // Set previous node's next to current node's next
                }
                delete temp; // Delete the node
                return;
            }
            temp = temp->next;
        }

        // If we reach here, the product wasn't found
        cout << "Product not found!" << endl;
    }

    void displayProducts(Node* head) {
        Node* current = head;
        while (current != NULL) {
            cout << "Product ID: " << current->product.getID() << ", ";
            cout << "Name  : " << current->product.getName() << ", ";
            cout << "Stock : " << current->product.getStock() << ", ";
            cout << "Price : $" << current->product.getPrice() << endl;
            current = current->next;
        }
    }
    
    //serching for a specific product to be found
    void updateStock(Node *&head, int key){
    	
    	Node* temp=head;
    	
    	if(head==NULL){
    		cout<<"List is Empty or id doesnot exist.";
    		return;
		}
			// Case: Search for the product and update its stock
		
		while(temp!=NULL){
			
			if(temp->product.getID()==key){
			int stock;
        	cout <<"Your product is found. Update Stock!"; cout<<endl;
        	cout<<"ID    : "<<temp->product.getID()<<endl;
        	cout<<"Name  : "<<temp->product.getName()<<endl;
        	cout<<"Price : "<<temp->product.getPrice()<<endl;
        	cout<<"Enter new Stock : ";
			cin>>stock;
			stock=stock+temp->product.getStock();
			temp->product.setStock(stock);
        	return;
			}
			
			temp=temp->next;
		}
	}
	
	 //serching for a specific product to be found
    void updatePrice(Node *head, int key){
    	
    	Node* temp=head;
    	
    	if(head==NULL){
    		cout<<"List is Empty.";
    		return;
		}
		
		// Case: Search for the product and update its price
		
		while(temp!=NULL){
			
			if(temp->product.getID()==key){
			float price;
        	cout <<"Your product is found. Update Stock!";
        	cout<<"ID    : "<<temp->product.getID()<<endl;
        	cout<<"Name  : "<<temp->product.getName()<<endl;
        	cout<<"Stock : "<<temp->product.getStock()<<endl;
        	cout<<"Enter new Price : ";
			cin>>price;
			temp->product.setPrice(price);
			
        	return;
			}
			
			temp=temp->next;
		}
	}
    
    
    //verification process of admin
    bool verify() {
    string password = "1234"; // Hardcoded password
    string pass;
    int count = 0; // Counter allowing user to enter password only 3 times

    // Loop will run up to 3 times for password attempts
    do {
        cout << "\n\nVerification Process" << endl;
        cout << "Enter Password: ";
        cin >> pass;

        // Verify password
        if (pass == password) {
            cout << "\nLogged in Successfully." << endl;
            return true; // Successfully logged in
        } else {
            cout << "Wrong password, try again." << endl;
        }

        count++;
    } while (count < 3); // Give up to 3 attempts

    // In case of attempts exceeded
    cout << "\n\nAttempts exceeded.\n!Access Denied! Check your email for instructions." << endl;
    return false; // Access denied after 3 failed attempts
}


   
   
void produceBill(Node *head) {
    int a; // Variable for the number of products in the bill
    cout << "\n\n\n\n           Bill Production System    \n";
    cout << "\nEnter total number of Products for which you want to create the bill: ";
    cin >> a;

    // Initialize the total bill amount
    int Bill = 0;

    // Check if the list is empty
    if (head == NULL) {
        cout << "The product list is empty. Cannot generate a bill.\n";
        return;
    }

    for (int i = 0; i < a; i++) {
        Node *temp = head;
        int id, quantity = 0;
        bool found = false; // Flag to check if the product is found

        cout << "\nEnter ID of Product: ";
        cin >> id;

        // Traverse the linked list to find the required product
        while (temp != NULL) {
            if (temp->product.getID() == id) {
                found = true;
                cout << "Name           : " << temp->product.getName() << "\n";
                cout << "Price (single) : " << temp->product.getPrice() << "\n";

                cout << "Enter quantity of Product purchased: ";
                cin >> quantity;

                if (quantity <= 0|| quantity>temp->product.getStock()) {
                    cout << "Invalid quantity entered. Skipping this product.\n";
                    break;
                }

                cout << "Total Price    : " << quantity * temp->product.getPrice() << "\n";
                Bill += (quantity * temp->product.getPrice());
                int stock;
                stock=temp->product.getStock()-quantity;
                temp->product.setStock(stock);
                break;
            }
            temp = temp->next;
        }

        if (!found) {
            cout << "Product with ID " << id << " not found.\n";
        }
    }

    cout << "\nTotal Payable Amount: " << Bill << " $\n";
}
  void addEmployee(NodeE* &head2, Employee e) {
        NodeE* newNode = new NodeE(e);
        NodeE* tail = NULL;

        if (head2 == NULL) {
            head2 = newNode;
            tail  = newNode;
            return;
        }

        // Traverse to the last node
        tail = head2;
        while (tail->next != NULL) {
            tail = tail->next;
        }

        tail->next = newNode;
        newNode->prev = tail;
    }

void deleteEmployee(NodeE* &head2, int key) {
        NodeE* temp = head2;

        // If the list is empty
        if (head2 == NULL) {
            cout << "List is empty!" << endl;
            return;
        }

        // Case 1: The employee to be deleted is the head node
        if (temp != NULL && temp->employee.getID() == key) {
            head2 = temp->next;  // Change head to the next node
            if (head2 != NULL) {
                head2->prev = NULL; // Set previous of new head to NULL
            }
            delete temp;  // Delete the head node
            return;
        }

        // Case 2: Search for the employee and delete it
        while (temp != NULL) {
            if (temp->employee.getID() == key) {
                if (temp->next != NULL) {
                    temp->next->prev = temp->prev; // Set next node's prev to current node's prev
                }
                if (temp->prev != NULL) {
                    temp->prev->next = temp->next; // Set previous node's next to current node's next
                }
                delete temp; // Delete the node
                return;
            }
            temp = temp->next;
        }

        // If we reach here, the employee wasn't found
        cout << "Employee not found!" << endl;
    }

void displayEmployees(NodeE* head2) {
        NodeE* current = head2;
        while (current != NULL) {
            cout << "Employee ID: " << current->employee.getID() << ", ";
            cout << "Name: " << current->employee.getName() << ", ";
            cout << "Position: " << current->employee.getPosition() << ", ";
            cout << "Salary: $" << current->employee.getSalary() << endl;
            current = current->next;
        }
    }

}; //end class Martmanagement

int main() {
	
	int person;
	Product P;
	Employee E;
    Node* head = NULL;
    NodeE* head2 = NULL;
    MartManagement M1;
    
    Product P1(123,"Banana",20,2);
	M1.addProduct(head,P1);
	
	Product P2(124,"Juice",30,3);
	M1.addProduct(head,P2);
	
	Product P3(125,"Oranges",10,4);
	M1.addProduct(head,P3);
	
	Product P4(126,"Chocolates",30,2);
	M1.addProduct(head,P4);
	
	Product P5(127,"Nuts",20,3);
	M1.addProduct(head,P5);
	
	Product P6(128,"Cream",30,4);
	M1.addProduct(head,P6);
	
	Product P7(129,"Butter",10,3);
	M1.addProduct(head,P7);
	
	Product P8(130,"Meat",30,10);
	M1.addProduct(head,P8);
	
	Product P9(131,"Cabbage",30,3);
	M1.addProduct(head,P9);
	
	Product P10(132,"Cold drink",30,5);
	M1.addProduct(head,P10);
	
	Employee E1(401,"Yumna","Manager",50000);
	M1.addEmployee(head2, E1);
	
	Employee E2(402,"Amna","Sales",20000);
	M1.addEmployee(head2, E2);
	
	Employee E3(403,"Alina","Sales",20000);
	M1.addEmployee(head2, E3);
	
	Employee E4(404,"Saman","Sales",20000);
	M1.addEmployee(head2, E4);
	
	Employee E5(405,"Sahil","Sales",20000);
	M1.addEmployee(head2, E5);
	
	Employee E6(406,"Ahmad","Sales",20000);
	M1.addEmployee(head2, E6);
	
	Employee E7(407,"Haad","sales",20000);
	M1.addEmployee(head2, E7);
	
	Employee E8(408,"Ammar","Sales",20000);
	M1.addEmployee(head2, E8);
	
	MartManagement mart;
    
    mart.addProductToQueue(P1);
    mart.addProductToQueue(P2);
    mart.addProductToQueue(P3);
    mart.addProductToQueue(P4);
    mart.addProductToQueue(P5);
    mart.addProductToQueue(P6);
    mart.addProductToQueue(P7);
    mart.addProductToQueue(P8);
    mart.addProductToQueue(P9);
    mart.addProductToQueue(P10);


    cout<<"\n\n\n\n                              My Mart\n";
	cout<<"\n                     A name of Quality and Trust "<<endl<<endl;
	cout<<"-----------------------------------------------------------------------------"<<endl;
	cout<<"|                                                                           |"<<endl;
	cout<<"|                        Mart Management System                             |"<<endl;
	cout<<"|                              System                                       |"<<endl;
	cout<<"|                                                                           |"<<endl;
    cout<<"|                                                                           |"<<endl;
	cout<<"-----------------------------------------------------------------------------"<<endl;

  system("PAUSE");
  system("CLS");
  cout<<"\n\n\n\n\n          Admin Verification System ";
  int choice;

if (M1.verify()) {
    do {
        cout << "\n1. Product Management";
        cout << "\n2. Employees management";
        cout << "\n3. Produce Bill";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        system("PAUSE");
        system("CLS");

        switch (choice) {
            case 1: {
                int choice2;
                do {
                    cout << "\n1. Add new Product";
                    cout << "\n2. Delete a Product";
                    cout << "\n3. Update a product";
                    cout << "\n4. Display products";
                    cout << "\n5. Exit";
                    cout << "\nEnter your choice: ";
                    cin >> choice2;

                    system("PAUSE");
                    system("CLS");

                    switch (choice2) {
                        case 1: {
                            Node* check = head;
                            int key, stock;
                            string name;
                            float price;

                            bool idExists;
                            do {
                                cout << "Enter ID for product: ";
                                cin >> key;

                                idExists = false;
                                Node* temp = head;
                                while (temp != NULL) {
                                    if (temp->product.getID() == key) {
                                        cout << "ID already present. Enter again.\n";
                                        idExists = true;
                                        break;
                                    }
                                    temp = temp->next;
                                }
                            } while (idExists);

                            cout << "Enter Name for product: ";
                            cin >> name;
                            cout << "Enter Price for product: ";
                            cin >> price;
                            cout << "Enter Stock for product: ";
                            cin >> stock;

                            P.setID(key);
                            P.setName(name);
                            P.setPrice(price);
                            P.setStock(stock);

                            M1.addProduct(head, P);
                            break;
                        }
                        case 2: {
                            int key;
                            cout << "Enter ID for product to be deleted: ";
                            cin >> key;
                            M1.deleteProduct(head, key);
                            break;
                        }
                        case 3: {
                            int choice3;
                            do {
                                cout << "\n1. Update Stock";
                                cout << "\n2. Update Price";
                                cout << "\n3. Exit";
                                cout << "\nEnter your choice: ";
                                cin >> choice3;

                                system("PAUSE");
                                system("CLS");

                                switch (choice3) {
                                    case 1: {
                                        int id;
                                        cout << "Enter ID of Product to update stock: ";
                                        cin >> id;
                                        M1.updateStock(head, id);
                                        break;
                                    }
                                    case 2: {
                                        int id;
                                        cout << "Enter ID of Product to update price: ";
                                        cin >> id;
                                        M1.updatePrice(head, id);
                                        break;
                                    }
                                    case 3:
                                        cout << "Exiting product update menu...\n";
                                        break;
                                    default:
                                        cout << "Invalid choice. Try again.\n";
                                }
                            } while (choice3 != 3);
                            break;
                        }
                        case 4:
                            M1.displayProducts(head);
                            break;
                        case 5:
                            cout << "Exiting Product Management menu...\n";
                            break;
                        default:
                            cout << "Invalid choice. Try again.\n";
                    }
                } while (choice2 != 5);
                break;
            }
            case 2: {
                int choice4;
                do {
                    cout << "\n1. Add new Employee";
                    cout << "\n2. Delete an Employee";
                    cout << "\n3. Display Employees";
                    cout << "\n4. Exit";
                    cout << "\nEnter your choice: ";
                    cin >> choice4;

                    system("PAUSE");
                    system("CLS");

                    switch (choice4) {
                        case 1: {
                            NodeE* check = head2;
                            int key;
                            string name, position;
                            float salary;

                            bool idExists;
                            do {
                                cout << "Enter ID for Employee: ";
                                cin >> key;

                                idExists = false;
                                NodeE* temp = head2;
                                while (temp != NULL) {
                                    if (temp->employee.getID() == key) {
                                        cout << "ID already present. Enter again.\n";
                                        idExists = true;
                                        break;
                                    }
                                    temp = temp->next;
                                }
                            } while (idExists);

                            cout << "Enter Name for Employee: ";
                            cin >> name;
                            cout << "Enter Position for Employee: ";
                            cin >> position;
                            cout << "Enter Salary for Employee: ";
                            cin >> salary;

                            E.setID(key);
                            E.setName(name);
                            E.setPosition(position);
                            E.setSalary(salary);

                            M1.addEmployee(head2, E);
                            break;
                        }
                        case 2: {
                            int key;
                            cout << "Enter ID for Employee to be removed: ";
                            cin >> key;
                            M1.deleteEmployee(head2, key);
                            break;
                        }
                        case 3:
                            M1.displayEmployees(head2);
                            break;
                        case 4:
                            cout << "Exiting Employee Management menu...\n";
                            break;
                        default:
                            cout << "Invalid choice. Try again.\n";
                    }
                } while (choice4 != 4);
                break;
            }
            case 3:
               {
    cout << "Produce Bill\n";

    int productID, quantity;
    float totalAmount = 0.0;
    char more = 'y';

    do {
        cout << "Enter Product ID to buy: ";
        cin >> productID;

        // Search for product in linked list
        Node* temp = head;
        bool found = false;
        while (temp != NULL) {
            if (temp->product.getID() == productID) {
                found = true;

                cout << "Enter quantity: ";
                cin >> quantity;

                if (quantity <= temp->product.getStock()) {
                    float price = temp->product.getPrice() * quantity;
                    totalAmount += price;
                    cout << "Added " << quantity << " x " << temp->product.getName() 
                         << " = " << price << endl;

                    // Update stock
                    int newStock = temp->product.getStock() - quantity;
                    temp->product.setStock(newStock);
                } else {
                    cout << "Insufficient stock. Available: " << temp->product.getStock() << endl;
                }
                break;
            }
            temp = temp->next;
        }
        if (!found) {
            cout << "Product not found!\n";
        }

        cout << "Add more products? (y/n): ";
        cin >> more;

    } while (more == 'y' || more == 'Y');

    cout << "\nTotal Bill Amount = " << totalAmount << endl;
    break;
}

            case 4:
                cout << "Exiting the program...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

        system("PAUSE");
        system("CLS");

    } while (choice != 4);
}
}
