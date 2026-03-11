#include <iostream>
#include <fstream>
using namespace std;

const int N = 20, M = 20;

void task1();
void task2();
void task3();

bool get_mas(char* filename, int in_mas[N],int & in_n);
bool get_matr(char* filename, int in_matr[M][N],int & in_m, int & in_n);

void show_mas(const int in_mas[N],const int n);
void write_mas(const int in_mas[N],const int n);
void show_matr(const int matr[M][N],const int m, const int n);

void processed_task_1(int mas[N],int & n);
void remove_item(int mas[N],int & n, int index);

void processed_task_2(const int matr[M][N],const int m, const int n);

void binary_insertion_sort(int mas[N], int n);

int main()
{
    int num;

    do{
        cout << "Task num: ";
        cin >> num;
        cin.ignore(32767, '\n');

        switch(num){
            case 0: cout<<"Exit..."<<endl; break;
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            default: cout<<"Wrong task num!"<<endl;
        }

    }while(num!=0);
}


void task1(){

    int mas[N];
    int size;
    char filename[100];

    cout<<"Enter filename (array_in.txt): ";
    cin.getline(filename,100);

    if (get_mas(filename,mas,size)){

        cout<<"Source array: ";
        show_mas(mas,size);

        processed_task_1(mas,size);

        cout<<"Transformed array: ";
        show_mas(mas,size);

        write_mas(mas,size);
    }
}


void processed_task_1(int mas[N],int & n){

    for(int i=1;i<n;i++){

        if(mas[i]==mas[i-1]){
            remove_item(mas,n,i);
            i--;
        }

    }

}


void remove_item(int mas[N],int & n, int index){

    for(int i=index+1;i<n;i++){
        mas[i-1]=mas[i];
    }

    n--;
}


void task2(){

    int matr[M][N];
    int row,col;
    char filename[100];

    cout<<"Enter filename (matr_in.txt): ";
    cin.getline(filename,100);

    if(get_matr(filename,matr,row,col)){

        cout<<"Source matrix:"<<endl;
        show_matr(matr,row,col);

        processed_task_2(matr,row,col);
    }
}


void processed_task_2(const int matr[M][N],const int m,const int n){

    for(int i=0;i<m;i+=2){

        double sum=0;

        for(int j=0;j<n;j++){
            sum+=matr[i][j];
        }

        cout<<"Row "<<i+1<<" average = "<<sum/n<<endl;
    }

}

void task3(){

    int mas[N];
    int n;

    cout<<"Enter array size: ";
    cin>>n;

    cout<<"Enter elements:"<<endl;

    for(int i=0;i<n;i++){
        cin>>mas[i];
    }

    cout<<"Source array: ";
    show_mas(mas,n);

    binary_insertion_sort(mas,n);

    cout<<"Sorted array: ";
    show_mas(mas,n);
}


void binary_insertion_sort(int mas[N], int n){

    for(int i=1;i<n;i++){

        int key=mas[i];
        int left=0;
        int right=i-1;

        while(left<=right){

            int mid=(left+right)/2;

            if(mas[mid]<key)
                right=mid-1;
            else
                left=mid+1;

        }

        for(int j=i-1;j>=left;j--){
            mas[j+1]=mas[j];
        }

        mas[left]=key;
    }
}


bool get_mas(char* filename, int in_mas[N],int & in_n){

    ifstream fin(filename);

    if(!fin.is_open()){
        cout<<"Error! Can't open file!"<<endl;
        return false;
    }

    fin>>in_n;

    for(int i=0;i<in_n;i++){
        fin>>in_mas[i];
    }

    fin.close();
    return true;
}

bool get_matr(char* filename, int in_matr[M][N],int & in_m, int & in_n){

    ifstream fin(filename);

    if(!fin.is_open()){
        cout<<"Error! Can't open file!"<<endl;
        return false;
    }

    fin>>in_m;
    fin>>in_n;

    for(int i=0;i<in_m;i++){
        for(int j=0;j<in_n;j++){
            fin>>in_matr[i][j];
        }
    }

    fin.close();
    return true;
}

void show_mas(const int mas[N],const int n){

    for(int i=0;i<n;i++){
        cout<<mas[i]<<" ";
    }

    cout<<endl;
}

void write_mas(const int mas[N],const int n){

    ofstream fout("array_out.txt");

    for(int i=0;i<n;i++){
        fout<<mas[i]<<" ";
    }

    fout.close();
}

void show_matr(const int matr[M][N],const int m,const int n){

    for(int i=0;i<m;i++){

        for(int j=0;j<n;j++){
            cout<<matr[i][j]<<" ";
        }

        cout<<endl;
    }
}