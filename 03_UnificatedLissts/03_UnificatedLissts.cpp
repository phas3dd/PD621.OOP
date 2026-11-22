#include <iostream>
using namespace std;

class Array {
private:
    int* arr;
    int size;
public:
    Array() : arr(nullptr), size(0) {};
    Array(int size) 
    {
        if (size <= 0) 
        {
            this->arr = nullptr;
            this->size = 0;
            return;
        }
        this->size = size;
        this->arr = new int[this->size];
        for (int i = 0; i < this->size; i++) 
        {
            this->arr[i] = 0;
        }
    }

    Array(const Array& second)
    {
        this->size = second.size;
        if (this->size <= 0) 
        {
            this->arr = nullptr;
            return;
        }
        this->arr = new int[this->size];
        for (int i = 0; i < this->size; i++)
        {
            this->arr[i] = second.arr[i];
        }
    }
    ~Array() 
    {
        delete[] this->arr;
    }

    void Input(int choice) 
    {
        if (this->size == 0)
        {
            cout << "Massive is empty";
            return;
        }
        for (int i = 0; i < this->size; i++)
        {
            if (choice == 1)
            {
                cin >> this->arr[i];
            }
            else if (choice == 2)
            {
                this->arr[i] = rand() % 100;
            }
        }
    }

    void Print() 
    {
        if (this->size == 0)
        {
            cout << "Massive is empty";
            return;
        }
        for (int i = 0; i < this->size; i++)
        {
            cout << this->arr[i] << " ";
        }
        cout << endl;
    }

    void AddElement(int val)
    {
        int* temp = new int[this->size + 1];
        for (int i = 0; i < this->size; i++) 
        {
            temp[i] = this->arr[i];
        }
        temp[this->size] = val;
        delete[] this->arr;
        this->arr = temp;
        this->size++;
    }

    void DeleteByPosition(int pos)
    {
        int* temp = new int[this->size - 1];
        for (int i = 0, j = 0; i < this->size; i++) 
        {
            if (i != pos)
            {
                temp[j++] = this->arr[i];
            }
        }
        delete[] this->arr;
        this->arr = temp;
        this->size--;
    }

    void DeleteByValue(int val) 
    {
        for (int i = 0; i < this->size; i++)
        {
            if (this->arr[i] == val) {
                this->DeleteByPosition(i);
                return;
            }
        }
    }

    void SortElements(int choice)
    {
        for (int i = 0; i < this->size - 1; i++)
        {
            for (int j = 0; j < this->size - i - 1; j++) 
            {
                if ((choice == 1 and this->arr[j] > this->arr[j + 1]) or (choice == 2 and this->arr[j] < this->arr[j + 1])) 
                {
                    int t = this->arr[j];
                    this->arr[j] = this->arr[j + 1];
                    this->arr[j + 1] = t;
                }
            }
        }
    }

    void Max_Min_Avg()
    {
        int min = this->arr[0];
        int max = this->arr[0];
        int sum = 0;
        for (int i = 0; i < this->size; i++) 
        {
            if (this->arr[i] < min)
            {
                min = this->arr[i];
            }
            if (this->arr[i] > max)
            {
                max = this->arr[i];
            }
            sum += this->arr[i];
        }
        cout << "Min: " << min << endl << "Max: " << max << endl << "Average: " << sum / this->size << endl;
    }
};

int main() {
    Array a(4);
    a.Input(2); 
    a.Print();

    Array b = a;
    b.AddElement(77);
    b.SortElements(1);
    b.Print();
    b.Max_Min_Avg();

    b.DeleteByPosition(0);
    b.DeleteByValue(43);
    b.Print();
}