#include <cstdint>
#include <cstdio>
#include "linked-list.h"

ListNode* const reverse(ListNode* const head)
{
    ListNode* newHead = nullptr;
    ListNode* next    = head;
    ListNode* temp    = nullptr;

    if (nullptr == head)
    {
        // do nothing
    }
    else {
        while(nullptr != next)
        {
            temp = next;
            next = next->next;
            temp->next = newHead;
            newHead = temp;
        }
    }

    return const_cast<ListNode*>(newHead);
}

int main()
{
    ListNode* const head = readList();
    printList(head);

    ListNode* const middle = reverse(head);

    printList(middle);
    freeList(head);

    return (0);
}
