class MyQueue {
public:
    MyQueue() {
        
    } 

    stack<int> temp1; 
    stack<int> temp2;
    
    void push(int x) {
        temp1.push(x);
        
    }
    
    int pop() { 
        while(!temp1.empty()) { 
            int temp = temp1.top();
            temp1.pop();
            temp2.push(temp);
        } 

        int temp = temp2.top();
        temp2.pop();
        while(!temp2.empty()) {
            int x = temp2.top(); 
            temp2.pop();
            temp1.push(x); 
            
        }
        return temp; 
        
            
        
        
    }
    
    int peek() {
        while(!temp1.empty()) {
        int x = temp1.top();
        temp1.pop();
        temp2.push(x);
    }

    int ans = temp2.top();

    while(!temp2.empty()) {
        int x = temp2.top();
        temp2.pop();
        temp1.push(x);
    }

    return ans;
}
        
    
    
    bool empty() {
        if(temp1.empty()) { 
            return true;
        }

        return false;
        
    }
};

/**
 * Your MyQueue object will be instantiated and called as such:
 * MyQueue* obj = new MyQueue();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->peek();
 * bool param_4 = obj->empty();
 */