//
// Created by xxp on 2025/1/13.
//
#define InitSize 10
#define IncSize 5
#include <iostream>
using namespace std;

template <typename T>
class SeqList
{
public:
    SeqList(int length = InitSize);
    ~SeqList();

public:
    bool ListInsert(int i, const T& e);
    bool ListDelete(int i);
    bool GetElem(int i, T& e);
    int LocateElem(const T& e);

    void DispList();
    int ListLength();
    void ReverseList();

private:
    void IncreaseSize();

private:
    T* m_data;
    int m_length;
    int m_maxSize;
};

//
template <typename T>
SeqList<T>::SeqList(int length)
{
    m_data = new T[length];
    m_length = 0;
    m_maxSize = length;
}

//
template <typename T>
SeqList<T>::~SeqList()
{
    delete[] m_data;
    m_length = 0;
}

template <typename T>
bool SeqList<T>::ListInsert(int i, const T& e)
{
    //
    if (m_length >= m_maxSize)
    {
        cout << "顺序表已满，不能再进行插入操作了!" << endl;
        return false;
    }
    if (i < 1 || i > (m_length + 1))
    {
        cout << "元素" << e << "插入的位置" << i << "不合法，合法的位置是1到" << m_length + 1 << "之间" << endl;
        return false;
    }
    for (int j = m_length; j >= i; --j)
    {
        m_data[j] = m_data[j - 1];
    }
    m_data[i - 1] = e;
    cout << "成功在位置为" << i << "处插入元素" << m_data[i - 1] << "!" << endl;
    m_length++;
    return true;
}

// 删除第i个位置的元素
template <typename T>
bool SeqList<T>::ListDelete(int i)
{
    if (m_length < 1)
    {
        cout << "当前顺序表为空，不能删除任何数据!" << endl;
        return false;
    }
    if (i < 1 || i > m_length)
    {
        cout << "删除的位置" << i << "不合法，合法的位置是1到" << m_length << "之间!" << endl;
        return false;
    }
    cout << "成功删除位置为" << i << "的元素，该元素的值为" << m_data[i - 1] << "!" << endl;
    //从数组中第i+1个位置开始向后遍历所有元素，分别将这些位置中原有的元素向前移动一个位置
    for (int j = i; j < m_length; ++j)
    {
        m_data[j - 1] = m_data[j];
    }
    m_length--;
    return true;
}

//获得第i个位置的元素值
template <class T>
bool SeqList<T>::GetElem(int i, T& e) //参数e是引用类型参数，确保将该值带回调用者
{
    if (m_length < 1)
    {
        cout << "当前顺序表为空，不能获取任何数据!" << endl;
        return false;
    }
    if (i < 1 || i > m_length)
    {
        cout << "获取元素的位置" << i << "不合法，合法的位置是1到" << m_length << "之间!" << endl;
        return false;
    }
    e = m_data[i - 1];
    cout << "成功获取位置为" << i << "的元素，该元素的值为" << m_data[i - 1] << "!" << endl;
    return true;
}

template <class T>
int SeqList<T>::LocateElem(const T& e)
{
    for (int i = 0; i < m_length; ++i)
    {
        if (m_data[i] == e)
        {
            cout << "值为" << e << "的元素在顺序表中第一次出现的位置为" << i + 1 << "!" << endl;
            return i + 1;
        }
    }
    cout << "值为" << e << "的元素在顺序表中没有找到!" << endl;
    return -1;
}

template <class T>
void SeqList<T>::DispList()
{
    if (m_length < 1)
    {
        cout << "当前顺序表为空，没有任何数据!" << endl;
        return;
    }
    cout << "当前顺序表中的元素为:" << endl;
    for (int i = 0; i < m_length; ++i)
    {
        cout << m_data[i] << " ";
    }
    cout << endl;
}

template <class T>
int SeqList<T>::ListLength()
{
    return m_length;
}

template <class T>
void SeqList<T>::ReverseList()
{
    if (m_length <= 1)
    {
        //如果顺序表中没有元素或者只有一个元素，那么就不用做任何操作
        return;
    }
    T
        temp;
    for (int i = 0; i < m_length / 2; ++i)
    {
        temp = m_data[i];
        m_data[i] = m_data[m_length - i - 1];
        m_data[m_length - i - 1] = temp;
    }
}

template <class T>
void SeqList<T>::IncreaseSize()
{
    T* temp = m_data;
    m_data = new T[m_maxSize + IncSize];
    for (int i = 0; i < m_length; ++i)
    {
        m_data[i] = temp[i];
    }
    m_maxSize += IncSize;
    delete[] temp;
}

int main(int argc, char* argv[])
{
    SeqList<int> seqobj(10);
    seqobj.ListInsert(1, 15);
    seqobj.ListInsert(2, 10);
    seqobj.ListInsert(30, 8);
    seqobj.ListDelete(1);
    int eval = 0;
    seqobj.GetElem(1, eval); //如果GetElem()返回true，则eval中保存着获取到的元素值
    int findvalue = 10; //在顺序表中要找的元素值
    seqobj.LocateElem(findvalue);
    seqobj.ListInsert(2, 100);
    seqobj.DispList();
    cout << seqobj.ListLength() << endl;
    seqobj.ReverseList();
    seqobj.DispList();
    for (int i = 3; i < 30; ++i)
    {
        seqobj.ListInsert(i, i * 2);
    }
    seqobj.DispList();
}
