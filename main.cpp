#include<bits/stdc++.h>
// import std;
using namespace std;
string to_lowercase(string &str){
        string res="";
        for(char c:str){
            res+=tolower(c);
        }
        return res;
    }
class Post{
    public:
        int height;
        string data;
        time_t time_stamp;
        Post * left,* right;
    Post(string data){
        this->data=data;
        height=0;
        left=right=nullptr;
        time_stamp=time(nullptr);
    }

};
class USER{
    public:
        string name;
        vector<USER*> friends;
        Post* root;
    USER(string name){
        this->name=name;
        root=nullptr;
    }
    int getheight(Post* root){
        if(root==nullptr) return 0;
        return root->height;
    }
    int getbalance(Post* root){
        if(root==nullptr) return 0;
        return getheight(root->left)-getheight(root->right);
    }
    Post* right_rotation(Post* root){
        Post* X=root->left;
        Post* T2=X->right;
        X->right=root;
        root->left=T2;
        root->height=1+max(getheight(root->left),getheight(root->right));
        X->height=1+max(getheight(X->right),getheight(X->left));
        return X;
    }
    Post* left_rotation(Post* root){
        Post* X=root->right;
        Post* T2=X->left;
        X->left=root;
        root->right=T2;
        root->height=1+max(getheight(root->left),getheight(root->right));
        X->height=1+max(getheight(X->right),getheight(X->left));
        return X;
    }
    Post* insert(Post*root,Post* key){
        if(root==nullptr) return key;
        if(key->time_stamp<root->time_stamp){
            root->left=insert(root->left,key);
        }else if(key->time_stamp>root->time_stamp){
            root->right=insert(root->right,key);
        }else{
            return root;
        }
        root->height=1+max(getheight(root->left),getheight(root->right));
        int balance=getbalance(root);
        if(balance>1 && key->time_stamp<root->left->time_stamp){
            return right_rotation(root);
        }else if(balance>1 && key->time_stamp>root->left->time_stamp){
            root->left=left_rotation(root->left);
            return right_rotation(root);
        }else if(balance<-1 && key->time_stamp>root->right->time_stamp){
            return left_rotation(root);
        }else if(balance<-1 && key->time_stamp<root->right->time_stamp){
            root->right=right_rotation(root->right);
            return left_rotation(root);
        }
        return root;
    }
    void add_post(string post_content){
        if(root==nullptr){
            root=new Post(post_content);
        }else{
            Post* key=new Post(post_content);
            root=insert(root,key);
        }
    }
    void inorder(Post *root){
        if(root==nullptr) return;
        inorder(root->right);
        cout<<root->data<<endl;
        inorder(root->left);
    }
    void inorder2(Post *root,int n,int & count){
        if(n<=count || root==nullptr){
            return;
        }
        inorder2(root->right,n,count);
        if(count<n){
            cout<<root->data<<endl;
            count++;
        }
        inorder2(root->left,n,count);
    }
    void output_post(int n){
        if(n==-1){
            cout<<"All the post by you: "<<endl;
            inorder(root);
        }else if(n<-1){
            throw string("INVALID INPUT");
        }else{
            int count=0;
            cout<<"N or less that N post by you: "<<endl;
            inorder2(root,n,count);
        }
    }
};
class graph{
    public:
    unordered_map<string,USER*> mp;
    void add_user(string username){
        if(mp.find(username)!=mp.end()){
            throw string(username +" already present");
        }
        USER* temp= new USER(username);
        mp[username]=temp;
    }
    bool isPresent(USER* root,USER* user){
        vector<USER*> arr=root->friends;
        for(int i=0;i<arr.size();i++){
            if(arr[i]==user){
                return true;
            }
        }
        return false;
    }
    void add_friend(string user1,string user2){
        USER* temp1,*temp2;
        if(mp.find(user1)==mp.end()){
            throw string(user1+" doesn't found");
        }
        if(mp.find(user2)==mp.end()){
            throw string(user2+" doesn't found");
        }
        temp1=mp[user1];
        temp2=mp[user2];
        if(isPresent(temp1,temp2)){
            throw string("Already friends");
        }
        temp1->friends.push_back(temp2);
        temp2->friends.push_back(temp1);
    }
    void list_friend(string user){
        USER* temp=mp[user];
        vector<string> ans;
        vector<USER*> arr=temp->friends;
        if(arr.size()==0){
            throw string("NO friends are there");
        }
        for(int i=0;i<arr.size();i++){
            ans.push_back(arr[i]->name);
        }
        sort(ans.begin(),ans.end());
        cout<<"LIST OF FRIENDS: "<<endl;
        for(int i=0;i<ans.size();i++){
            cout<<ans[i]<<" ";
        }
        cout<<endl;
    }
    void suggest_friends(string user,int n){
        if(mp.find(user)==mp.end()){
            throw string(user+" doesn't found");
        }
        USER* temp=mp[user];
        unordered_map<string,int> check;
        check[temp->name]++;
        vector<USER*> arr=temp->friends;
        for(int i=0;i<arr.size();i++){
            check[arr[i]->name]++;
        }
        unordered_map<string,int> mutuals;
        for(int i=0;i<arr.size();i++){
            for(int j=0;j<arr[i]->friends.size();j++){
                if(check.find(arr[i]->friends[j]->name)==check.end()){
                    mutuals[arr[i]->friends[j]->name]++;
                }
            }
        }
        vector<pair<int,string>> suggestion;
        for(auto it:mutuals){
            suggestion.push_back({it.second,it.first});
        }
        sort(suggestion.begin(),suggestion.end(),[](pair<int,string> a,pair<int,string> b){
            if(a.first!=b.first){
                return a.first>b.first;
            }
            return a.second<b.second;
        });
        for(int i=0;i<min((int)suggestion.size(),n);i++){
            cout<<"Number of mutuals: "<<suggestion[i].first<<" Name : "<<suggestion[i].second<<endl;
        }
    } 
    int helper(USER* user1,USER* user2,unordered_map<string,int> &temp_map,queue<pair<USER*,int>>& q){
        if(user1==user2) return 0;
        while(!q.empty()){
            int distance=q.front().second;
            USER* user=q.front().first;
            q.pop();
            for(int i=0;i<user->friends.size();i++){
                if(user->friends[i]==user2){
                    return distance+1;
                }
                if(temp_map.find(user->friends[i]->name)==temp_map.end()){
                    temp_map[user->friends[i]->name]++;
                    q.push({user->friends[i],distance+1});
                }
            }
        }
        return -1;

    } 
    void degrees_of_separation(string user1,string user2){
        USER* temp1,*temp2;
        if(mp.find(user1)==mp.end()){
            throw string(user1+" not found");
        }
        if(mp.find(user2)==mp.end()){
            throw string(user2+" not found");
        }
        temp1=mp[user1];
        temp2=mp[user2];
        int ans=0;
        unordered_map<string,int> temp_map;
        queue<pair<USER*,int>> q;
        temp_map[temp1->name]++;
        q.push({temp1,0});
        cout<<helper(temp1,temp2,temp_map,q)<<endl;
    }
};
vector<string> input_array(string input){
    vector<string> arr;
    if(input.size()==0 ){
        throw string("Give some INPUT");
    }else if(input[0]==' '){
        throw string("Don't put space in front");
    }else{
        string str="";
        bool flag=0;
        // vector<string>temp;
        for(int i=0;i<input.size();i++){
            if(input[i]==' '){
                if(str.size()==0){
                    throw string("Give valid input");
                }
                if(!flag){
                    arr.push_back(str);
                    flag=1;
                }else{
                    arr.push_back(to_lowercase(str));
                }
                str="";
            }else{
                str+=input[i];
            }
        }
        if(str=="EXIT"){
            arr.push_back(str);
            str="";
        }
        if(!str.empty()){
            arr.push_back(to_lowercase(str));
        }
    }
    return arr;
}
int stringtointeger(const string &str) {
    if(str.empty())return -1;
    int start=0;
    bool neg=false;
    if(str[0]=='-') {
        neg=true;
        start=1;
        if(str.size()==1){
            throw string("INVALID INPUT");
        }
    }else if(str[0]=='+') {
        start=1;
        if(str.size()==1){
            throw string("INVALID INPUT");
        }
    }
    int result=0;
    for (int i=start;i<(int)str.size();i++) {
        if (!isdigit(str[i]))return -1;
        result = result * 10 + (str[i] - '0');
    }
    return neg? -result:result;
}

int main() {
    cout<<"SocialNet is HERE"<<endl;
    cout<<"Press HELP to know how to use it"<<endl;
    graph SocialNet;
    while(true){
        string input;
        getline(cin,input);
        try{
            vector<string> user_input=input_array(input);
            string cmd=user_input[0];
            if(cmd=="ADD_USER"){
                if(user_input.size()>2){
                    throw string("Too many arguments");
                }
                if(user_input.size()==1){
                    throw string("Give the name of user");
                }
                SocialNet.add_user(user_input[1]);
            }else if(cmd=="ADD_FRIEND"){
                if(user_input.size()==1){
                    throw string("Give the name of user");
                }else if(user_input.size()==2){
                    throw string("Too less argument");
                }else if(user_input.size()==3){
                    SocialNet.add_friend(user_input[1],user_input[2]);
                }else{
                    throw string("Too many arguments");
                }
            }else if(cmd=="LIST_FRIENDS"){
                if(user_input.size()>2){
                    throw string("Too many arguments");
                }
                if(user_input.size()==1){
                    throw string("Give the name of user");
                }
                SocialNet.list_friend(user_input[1]);
            }else if(cmd=="SUGGEST_FRIENDS"){
                if(user_input.size()==1|| user_input.size()==2){
                    throw string("Very Few Arguments");
                }else if(user_input.size()==3){
                    int N=stringtointeger(user_input[2]);
                    if(N<0){
                        throw string("INVALID INPUT");
                    }
                    SocialNet.suggest_friends(user_input[1],N);
                }
            }else if(cmd=="DEGREE_OF_SEPARATION"){
                if(user_input.size()==1){
                    throw string("Give the name of user");
                }else if(user_input.size()==2){
                    throw string("Too less argument");
                }else if(user_input.size()==3){
                    SocialNet.degrees_of_separation(user_input[1],user_input[2]);
                }else{
                    throw string("Too many arguments");
                }
            }else if(cmd=="ADD_POST"){
                if(user_input.size()==1 || user_input.size()==2){
                    throw string("Very Few Arguments");
                }
                string str="";
                for(int i=2;i<user_input.size();i++){
                    str+=user_input[i];
                    str+=" ";
                }
                USER* user;
                if(SocialNet.mp.find(user_input[1])==SocialNet.mp.end()){
                    throw string("User with this username doesn't exist");
                }else{
                    user=SocialNet.mp[user_input[1]];
                    user->add_post(str);
                }
            }else if(cmd=="OUTPUT_POST"){
                if(user_input.size()==1|| user_input.size()==2){
                    throw string("Very Few Arguments");
                }else if(user_input.size()==3){
                    int N=stringtointeger(user_input[2]);
                    if(N<-1){
                        throw string("INVALID INPUT");
                    }
                    USER* user;
                    if(SocialNet.mp.find(user_input[1])==SocialNet.mp.end()){
                        throw string("User with this username doesn't exist");
                    }else{
                        user=SocialNet.mp[user_input[1]];
                        user->output_post(N);
                    }  
                }
            }else if(cmd=="EXIT"){
                if(user_input.size()>1){
                    throw string("ENTER EXIT ONLY");
                }else{
                    break;
                }
            }else{
                throw string("Give valid command");
            }
        }
        catch(const string &err){
            cout<<"Error"<<" "<<err<<endl;
        }
    }

    return 0;
}