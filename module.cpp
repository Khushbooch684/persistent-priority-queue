#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

struct Entry {
    int id;
    int priority;
    std::string value;
};

class PersistentPriorityQueue {
private:
    vector<Entry> heap;
    string filePath;
    int nextId;
    void swapEntries(int i, int j);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void save();
    void load();

public:
     PersistentPriorityQueue();

    int insert(int priority, string value);
    bool extract_min(Entry &result);
    bool extract_max(Entry &result);
    bool peek(Entry &result);
    bool update(int id, int newPriority);
    bool remove(int id);
    bool is_empty();

};

// Constructor
PersistentPriorityQueue::PersistentPriorityQueue() {
    filePath = "data/priority_queue.db";
    nextId = 1;
      load();
}
void PersistentPriorityQueue::swapEntries(int i, int j) {
    Entry temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

void PersistentPriorityQueue::heapifyUp(int index) {

    while(index > 0) {

        int parent = (index - 1) / 2;

        if(heap[parent].priority <= heap[index].priority)
            break;

        swapEntries(parent, index);

        index = parent;
    }
}

void PersistentPriorityQueue::heapifyDown(int index) {

    int n = heap.size();

    while (true) {

        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < n &&
            heap[left].priority < heap[smallest].priority) {
            smallest = left;
        }

        if (right < n &&
            heap[right].priority < heap[smallest].priority) {
            smallest = right;
        }

        if (smallest == index)
            break;

        swapEntries(index, smallest);

        index = smallest;
    }
}

void PersistentPriorityQueue::load(){

    ifstream file(filePath.c_str());

    if(!file)
        return;

    heap.clear();

    file>>nextId;

    file.ignore();

    string line;

    while(getline(file,line)){

        stringstream ss(line);

        Entry e;

        string idStr,priorityStr,valueStr;

        getline(ss,idStr,'|');
        getline(ss,priorityStr,'|');
        getline(ss,valueStr);

        e.id=stoi(idStr);
        e.priority=stoi(priorityStr);
        e.value=valueStr;

        heap.push_back(e);

    }

    for(int i=(heap.size()/2)-1;i>=0;i--){

        heapifyDown(i);

    }

    file.close();
}

void PersistentPriorityQueue::save(){

    ofstream file(filePath.c_str());

    if(!file)
        return;

    file<<nextId<<endl;

    for(int i=0;i<heap.size();i++){

        file<<heap[i].id<<"|"
            <<heap[i].priority<<"|"
            <<heap[i].value<<endl;

    }

    file.close();
}


// Stub implementations
int PersistentPriorityQueue::insert(int priority, string value) {
   
    Entry newEntry;

    newEntry.id = nextId++;
    newEntry.priority = priority;
    newEntry.value = value;

    heap.push_back(newEntry);

    heapifyUp(heap.size() - 1);
    save();

    return newEntry.id;
}

bool PersistentPriorityQueue::extract_min(Entry &result) {
   
    if (heap.empty()) {
        save();
        return false;
    }

    result = heap[0];

    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()){ 
        heapifyDown(0);
    }
    save();
    return true;
}

bool PersistentPriorityQueue::extract_max(Entry &result) {
    
    if(heap.empty())
        return false;

    int maxIndex = 0;

    for(int i = 1; i < heap.size(); i++){

        if(heap[i].priority > heap[maxIndex].priority)
            maxIndex = i;

    }

    result = heap[maxIndex];

    heap[maxIndex] = heap.back();
    heap.pop_back();

    if(maxIndex < heap.size()){

        heapifyDown(maxIndex);
        heapifyUp(maxIndex);

    }
    save();
    return true;
}

bool PersistentPriorityQueue::peek(Entry &result) {
   
    if (heap.empty()){ 
        save();
        return false;
    }

    result = heap[0];

    save();
    return true;
}

bool PersistentPriorityQueue::update(int id, int newPriority) {
   for(int i=0;i<heap.size();i++){

        if(heap[i].id==id){

            int oldPriority = heap[i].priority;

            heap[i].priority = newPriority;

            if(newPriority < oldPriority){

                heapifyUp(i);

            }
            else if(newPriority > oldPriority){

                heapifyDown(i);

            }
            save();
            return true;

        }

    }

    return false;
}

bool PersistentPriorityQueue::remove(int id) {
     for(int i=0;i<heap.size();i++){

        if(heap[i].id==id){

            heap[i]=heap.back();
            heap.pop_back();

            if(i<heap.size()){

                heapifyDown(i);
                heapifyUp(i);

            }

            save();

            return true;
        }

    }

    return false;
}


bool PersistentPriorityQueue::is_empty() {
    return heap.empty();
}

int main() {

    PersistentPriorityQueue pq;
    Entry task;

    int choice;

    do {

        cout << "\n===== Persistent Priority Queue =====\n";
        cout << "1. Insert\n";
        cout << "2. Peek\n";
        cout << "3. Extract Min\n";
        cout << "4. Extract Max\n";
        cout << "5. Update Priority\n";
        cout << "6. Delete\n";
        cout << "7. Check Empty\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;
         switch(choice){

            case 1:{

                int priority;
                string value;

                cout<<"Enter priority: ";
                cin>>priority;

                cin.ignore();

                cout<<"Enter task: ";
                getline(cin,value);

                int id=pq.insert(priority,value);

                cout<<"Inserted with ID "<<id<<endl;

                break;
            }
  case 2:{

                if(pq.peek(task)){

                    cout<<"Top Task\n";
                    cout<<"ID: "<<task.id<<endl;
                    cout<<"Priority: "<<task.priority<<endl;
                    cout<<"Task: "<<task.value<<endl;

                }
                else{

                    cout<<"Queue is empty\n";

                }

                break;
            }
  case 3:{

                if(pq.extract_min(task)){

                    cout<<"Removed Minimum\n";
                    cout<<"ID: "<<task.id<<endl;
                    cout<<"Priority: "<<task.priority<<endl;
                    cout<<"Task: "<<task.value<<endl;

                }
                else{

                    cout<<"Queue is empty\n";

                }

                break;
            }
              case 4:{

                if(pq.extract_max(task)){

                    cout<<"Removed Maximum\n";
                    cout<<"ID: "<<task.id<<endl;
                    cout<<"Priority: "<<task.priority<<endl;
                    cout<<"Task: "<<task.value<<endl;

                }
                else{

                    cout<<"Queue is empty\n";

                }

                break;
            }

            case 5:{

                int id,newPriority;

                cout<<"Enter ID: ";
                cin>>id;

                cout<<"Enter new priority: ";
                cin>>newPriority;

                if(pq.update(id,newPriority))
                    cout<<"Priority updated\n";
                else
                    cout<<"ID not found\n";

                break;
            }
              case 6:{

                int id;

                cout<<"Enter ID: ";
                cin>>id;

                if(pq.remove(id))
                    cout<<"Task deleted\n";
                else
                    cout<<"ID not found\n";

                break;
            }
      case 7:{

                if(pq.is_empty())
                    cout<<"Queue is empty\n";
                else
                    cout<<"Queue is not empty\n";

                break;
            }

            case 8:

                cout<<"Exiting...\n";
                break;

            default:

                cout<<"Invalid choice\n";
        }

    }while(choice!=8);
    
    return 0;
   
    
  
}