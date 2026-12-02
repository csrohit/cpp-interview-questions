#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstdint>
#include <cstdio>
#include <fstream>
#include <ostream>

using std::ostream;
/**
 * Node represents a singly linked list element.
 * It stores an integer value and a pointer to the next node.
 */
class Node
{
  public:
    int       val;
    ListNode* next;

    /**
     * Construct a node with the given integer value.
     * @param d The value stored in the node.
     */
    Node(int d) : val(d), next(nullptr) {};

    /**
     * Print the node value to the provided output stream.
     */
    friend ostream& operator<<(ostream& os, const Node& node);
};

/**
 * Singly linked list helper class.
 * Maintains pointers to both head and tail to allow efficient insertion.
 */
class LinkedList
{
  public:
    ListNode* head;
    ListNode* tail;

    LinkedList() : head(nullptr), tail(nullptr) {};

    void insert(int val)
    {
        ListNode* node = new ListNode(val);

        if (nullptr == head)
        {
            head = node;
            tail = head;
        }
        else
        {
            tail->next = node;
            tail       = tail->next;
        }
    }


    ListNode* reverse(ListNode* head)
    {
        ListNode* curr = head;
        ListNode* prev = nullptr;

        while (curr) {
            ListNode* next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }

        return prev;
    }

    ~LinkedList()
    {
        ListNode* node = head;
        while (nullptr != node)
        {
            ListNode* next = node->next;
            delete node;
            node = next;
        }

        head = nullptr;
    }

    /**
     * Print the list contents using the provided output stream.
     */
    friend ostream& operator<<(ostream& os, const LinkedList& node);

    int readFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
        {
            return -1; // could not open file
        }

        int n = 0;
        if (!(file >> n))
        {
            return -2; // invalid char: expect integer
        }

        for (int i = 0; i < n; i++)
        {
            int val = 0;
            if (!(file >> val))
            {
                return -3;
            }
            insert(val);
        }

        return 0;
    }
};

/**
 * Read integer values from standard input until EOF and build a linked list.
 * Each integer becomes a new Node appended to the list.
 * @return Pointer to the head of the created list.
 */
Node* readList();

/**
 * Print the values in the list in order.
 * @param head The head of the list to print.
 */
void printList(Node* head);

/**
 * Free all nodes in the list and release allocated memory.
 * @param head The head of the list to free.
 */
void freeList(Node* head);

#endif
