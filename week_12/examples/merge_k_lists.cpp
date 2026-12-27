
// Решение на задачата за сливане на k списъка с приоритетна опашка (minheap)
class Solution {
public:

    struct Compare 
    {
        bool operator () (const ListNode* l, const ListNode* r) const
        {
            return l->val > r->val;
        } 
    };

    ListNode* mergeKLists(vector<ListNode*>& lists) {
        
        std::priority_queue<ListNode*, std::vector<ListNode*>, Compare> min_heap;

        for(ListNode* n : lists) 
        {
            if(n) min_heap.push(n);
        }

        ListNode dummy;
        ListNode* itt = &dummy;

        while(!min_heap.empty())
        {
            ListNode* curr = min_heap.top();
            min_heap.pop();

            itt->next = curr;
            if(curr->next) min_heap.push(curr->next);
            curr->next = nullptr;

            itt = itt->next;
        }

        return dummy.next;
    }
};
