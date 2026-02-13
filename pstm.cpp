#include <iostream>
#include <string>
using namespace std;

#define SIZE 20

struct PrintJob {
    int jobId;
    string owner;
    string document;
    int pages;
};

class PrintQueue {
    PrintJob queue[SIZE];
    int front, rear, count;

public:
    PrintQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == SIZE;
    }

    void enqueue(PrintJob job) {
        if (isFull()) {
            cout << "Print Queue Full. Job rejected.\n";
            return;
        }
        rear = (rear + 1) % SIZE;
        queue[rear] = job;
        count++;
        cout << "Print job submitted successfully.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "No print jobs to process.\n";
            return;
        }
        PrintJob job = queue[front];
        front = (front + 1) % SIZE;
        count--;
        cout << "Printed Job ID: " << job.jobId
             << " (" << job.document << ")\n";
    }

    void peek() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        PrintJob job = queue[front];
        cout << "Next Job -> ID: " << job.jobId
             << ", Owner: " << job.owner
             << ", Document: " << job.document
             << ", Pages: " << job.pages << endl;
    }

    void status() {
        cout << "Jobs in Queue: " << count << endl;
        cout << (isEmpty() ? "Queue is Empty\n" : "Queue is Not Empty\n");
    }
};

int main() {
    PrintQueue printer;
    int choice;

    do {
        cout << "\n1.Submit Job\n2.Process Job\n3.Peek Next Job\n4.Display Status\n0.Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            PrintJob job;
            cout << "Job ID: ";
            cin >> job.jobId;
            cout << "Owner Name: ";
            cin >> job.owner;
            cout << "Document Name: ";
            cin >> job.document;
            cout << "Pages: ";
            cin >> job.pages;
            printer.enqueue(job);
        }
        else if (choice == 2) {
            printer.dequeue();
        }
        else if (choice == 3) {
            printer.peek();
        }
        else if (choice == 4) {
            printer.status();
        }
    } while (choice != 0);

    return 0;
}
