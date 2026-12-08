#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <queue>
#include <chrono>


class ListQueue{
    struct Node{
        size_t data;
        Node* next;
        Node(size_t v):data(v),next(nullptr){}
    };

    Node* head=nullptr;
    Node* tail=nullptr;

public:
    ListQueue()=default;
    ListQueue(const ListQueue&)=delete;
    ListQueue& operator=(const ListQueue&)=delete;

    ~ListQueue(){
        while(!empty())pop();
    }

    bool empty()const{
        return head==nullptr;
    }

    void push(size_t v){
        Node* node=new Node(v);
        if(tail==nullptr){
            head=tail=node;
        }else{
            tail->next=node;
            tail=node;
        }
    }

    size_t front()const{
        return head->data;
    }

    void pop(){
        if(head==nullptr)return;
        Node* tmp=head;
        head=head->next;
        if(head==nullptr)tail=nullptr;
        delete tmp;
    }
};

void print_matrix(const std::vector<std::vector<int>>& matrix){
    std::cout<<"   ";
    for(size_t j=0;j<matrix.size();++j){
        std::cout<<std::setw(3)<<j+1;
    }
    std::cout<<'\n';
    for(size_t i=0;i<matrix.size();++i){
        std::cout<<std::setw(3)<<i+1;
        for(size_t j=0;j<matrix[i].size();++j){
            std::cout<<std::setw(3)<<matrix[i][j];
        }
        std::cout<<'\n';
    }
}

void print_list(const std::vector<std::vector<size_t>>& list_s){
    for(size_t i=0;i<list_s.size();++i){
        std::cout<<std::setw(2)<<i+1<<":";
        for(size_t j=0;j<list_s[i].size();++j){
            std::cout<<' '<<list_s[i][j]+1;
        }
        std::cout<<'\n';
    }
}

//1.1 генерация матрицы смежности неориентированного графа
std::vector<std::vector<int>> gen_matrix_s(std::mt19937& gen,size_t n){
    std::vector<std::vector<int>> matrix(n,std::vector<int>(n,0));
    std::uniform_int_distribution<int> distrib_edge(0,1);

    for(size_t i=0;i<n;++i){
        for(size_t j=i+1;j<n;++j){
            int value=distrib_edge(gen);
            matrix[i][j]=value;
            matrix[j][i]=value;
        }
    }
    return matrix;
}

std::vector<std::vector<size_t>> gen_list_s(
    const std::vector<std::vector<int>>& matrix_s){
    size_t n=matrix_s.size();
    std::vector<std::vector<size_t>> list_s(n);

    for(size_t i=0;i<n;++i){
        for(size_t j=0;j<n;++j){
            if(matrix_s[i][j]==1)list_s[i].push_back(j);
        }
    }
    return list_s;
}

//1.2: BFS по матрице смежности со стандартной очередью
void bfs_matrix_std(const std::vector<std::vector<int>>& matrix_s,
                    size_t start,std::vector<bool>& num,bool print){
    std::queue<size_t> q;
    q.push(start);
    num[start]=true;

    while(!q.empty()){
        size_t v=q.front();
        q.pop();
        if(print)std::cout<<v+1<<' ';

        for(size_t i=0;i<matrix_s.size();++i){
            if(matrix_s[v][i]==1 && !num[i]){
                q.push(i);
                num[i]=true;
            }
        }
    }
}

void posh_matrix_std(const std::vector<std::vector<int>>& matrix_s,
                     bool print=true){
    std::vector<bool> num(matrix_s.size(),false);
    for(size_t v=0;v<matrix_s.size();++v){
        if(!num[v])bfs_matrix_std(matrix_s,v,num,print);
    }
    if(print)std::cout<<'\n';
}

//1.3* по спискам смежности со стандартной std::queue
void bfs_list_std(const std::vector<std::vector<size_t>>& list_s,
                  size_t start,std::vector<bool>& num){
    std::queue<size_t> q;
    q.push(start);
    num[start]=true;

    while(!q.empty()){
        size_t v=q.front();
        q.pop();
        std::cout<<v+1<<' ';

        for(size_t i=0;i<list_s[v].size();++i){
            size_t to=list_s[v][i];
            if(!num[to]){
                q.push(to);
                num[to]=true;
            }
        }
    }
}

void posh_list_std(const std::vector<std::vector<size_t>>& list_s){
    std::vector<bool> num(list_s.size(),false);
    for(size_t v=0;v<list_s.size();++v){
        if(!num[v])bfs_list_std(list_s,v,num);
    }
    std::cout<<'\n';
}

//2.1* по матрице смежности с самописной очередью на списке
void bfs_matrix_custom(const std::vector<std::vector<int>>& matrix_s,
                       size_t start,std::vector<bool>& num,bool print){
    ListQueue q;
    q.push(start);
    num[start]=true;

    while(!q.empty()){
        size_t v=q.front();
        q.pop();
        if(print)std::cout<<v+1<<' ';

        for(size_t i=0;i<matrix_s.size();++i){
            if(matrix_s[v][i]==1 && !num[i]){
                q.push(i);
                num[i]=true;
            }
        }
    }
}

void posh_matrix_custom(const std::vector<std::vector<int>>& matrix_s,
                        bool print=true){
    std::vector<bool> num(matrix_s.size(),false);
    for(size_t v=0;v<matrix_s.size();++v){
        if(!num[v])bfs_matrix_custom(matrix_s,v,num,print);
    }
    if(print)std::cout<<'\n';
}

//2.2* сравнение времени работы двух реализаций очереди.
void benchmark(std::mt19937& gen){
    const std::vector<size_t> sizes={100,500,1000,2000,4000,8000};
    std::cout<<"\nЗАМЕР ВРЕМЕНИ (БЕЗ ВЫВОДА ВЕРШИН, мкс):\n";
    std::cout<<std::setw(8)<<"N"
             <<std::setw(14)<<"std::queue"
             <<std::setw(14)<<"ListQueue"<<'\n';

    for(size_t n:sizes){
        std::vector<std::vector<int>> g=gen_matrix_s(gen,n);

        auto t1=std::chrono::steady_clock::now();
        posh_matrix_std(g,false);
        auto t2=std::chrono::steady_clock::now();
        posh_matrix_custom(g,false);
        auto t3=std::chrono::steady_clock::now();

        auto us_std=std::chrono::duration_cast<std::chrono::microseconds>(t2-t1).count();
        auto us_custom=std::chrono::duration_cast<std::chrono::microseconds>(t3-t2).count();

        std::cout<<std::setw(8)<<n
                 <<std::setw(14)<<us_std
                 <<std::setw(14)<<us_custom<<'\n';
    }
}

int main(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> distrib_size(2,10);

    size_t n=distrib_size(gen);
    std::vector<std::vector<int>> matrix_s=gen_matrix_s(gen,n);
    std::vector<std::vector<size_t>> list_s=gen_list_s(matrix_s);

    std::cout<<"КОЛИЧЕСТВО ВЕРШИН: "<<n<<'\n';
    std::cout<<"\nМАТРИЦА СМЕЖНОСТИ:\n";
    print_matrix(matrix_s);

    std::cout<<"\nСПИСКИ СМЕЖНОСТИ:\n";
    print_list(list_s);

    std::cout<<"\nОБХОД В ШИРИНУ (МАТРИЦА, std::queue):\n";
    posh_matrix_std(matrix_s);

    std::cout<<"\nОБХОД В ШИРИНУ (СПИСКИ, std::queue):\n";
    posh_list_std(list_s);

    std::cout<<"\nОБХОД В ШИРИНУ (МАТРИЦА, ListQueue):\n";
    posh_matrix_custom(matrix_s);

    benchmark(gen);
    return 0;
}
