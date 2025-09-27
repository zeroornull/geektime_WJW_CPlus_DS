//
// Created by xxp on 2025/1/13.
//
//单链表中每个节点的定义
#include <iostream>
using namespace std;

//单链表中每个节点的定义
template <typename T> //T代表数据元素的类型
struct Node
{
    T data; //数据域，存放数据元素
    Node<T>* next; //指针域，指向下一个同类型（和本节点类型相同）节点
};

//单链表的定义
template <typename T>
class LinkList
{
public:
    LinkList(); //构造函数
    ~LinkList();//析构函数

public:
    bool ListInsert(int i, const T& e); //在第i个位置插入指定元素e
    bool InsertPriorNode(Node<T>* pcurr, const T& e);
    bool ListDelete(int i); //删除第i个位置的元素

    bool GetElem(int i, T& e); //获得第i个位置的元素值
    int LocateElem(const T& e); //按元素值查找其在单链表中第一次出现的位置

    void DispList(); //输出单链表中的所有元素
    int ListLength(); //获取单链表的长度
    bool Empty(); //判断单链表是否为空
    void ReverseList(); //翻转单链表


private:
    Node<T>* m_head; //头指针（指向链表第一个节点的指针，如果链表有头结点则指向头结点）
    int m_length; //单链表当前长度（当前有几个元素），为编写程序更加方便和提高程序运行效率而引入，但不是必须引入
};

//通过构造函数对单链表进行初始化
template <typename T>
LinkList<T>::LinkList()
{
    m_head = new Node<T>; //先创建一个头结点
    m_head->next = nullptr;
    m_length = 0; //头结点不计入单链表的长度
}


//在第i个位置（位置编号从1开始）插入指定元素e
template <typename T>
bool LinkList<T>::ListInsert(int i, const T& e)
{
    //判断插入位置i是否合法，i的合法值应该是1到length+1之间
    if (i < 1 || i > (m_length + 1))
    {
        cout << "元素" << e << "插入的位置" << i << "不合法，合法的位置是1到" << m_length + 1 << "之间!" << endl;
        return false;
    }

    Node<T>* p_curr = m_head;

    //整个for循环用于找到第i-1个节点
    for (int j = 0; j < (i - 1); ++j) //j从0开始，表示p_curr刚开始指向的是第0个节点（头结点）
    {
        p_curr = p_curr->next; //pcurr会找到当前要插入的位置，比如要在第2个位置插入，pcurr会指向第1个位置
    }
    Node<T>* new_node = new Node<T>;
    new_node->data = e;
    new_node->next = p_curr->next;
    p_curr->next = new_node;

    cout << "成功在位置为" << i << "处插入元素" << e << "!" << endl;
    m_length++; //实际表长+1
    return true;
}

template <typename T>
bool LinkList<T>::InsertPriorNode(Node<T>* pcurr, const T& e)
{
    if (pcurr == nullptr)
    {
        cout << "插入位置不合法" << endl;
        return false;
    }
    Node<T>* new_node = new Node<T>;
    new_node->data = e;
    new_node->next = pcurr->next;
    pcurr->next = new_node;
    return true;
}

template <typename T>
bool LinkList<T>::ListDelete(int i)
{
    if (m_length < 1)
    {
        cout << "单链表为空，无法删除元素!" << endl;
    }
    if (i < 1 || i > m_length)
    {
        cout << "删除的位置" << i << "不合法，合法的位置是1到" << m_length << "之间!" << endl;
        return false;
    }
    Node<T>* p_curr = m_head;
    for (int j = 0; j < i - 1; ++j)
    {
        p_curr = p_curr->next;
    }
    Node<T>* p_del = p_curr->next;
    p_curr->next = p_del->next;
    cout << "成功删除位置为" << i << "的元素，该元素的值为" << p_del->data << "!" << endl;
    m_length--;
    delete p_del;
    return true;
}

template <class T>
bool LinkList<T>::GetElem(int i, T& e)
{
    if (m_length < 1)
    {
        cout << "当前单链表为空，不能获取任何数据!" << endl;
        return false;
    }
    if (i < 1 || i > m_length)
    {
        cout << "获取元素的位置" << i << "不合法，合法的位置是1到" << m_length << "之间!" << endl;
        return false;
    }
    Node<T>* p_curr = m_head;
    for (int j = 0; j < i; ++j)
    {
        p_curr = p_curr->next;
    }
    e = p_curr->data;
    cout << "成功获取位置为" << i << "的元素，该元素的值为" << e << "!" << endl;
    return true;
}

template <class T>
void LinkList<T>::DispList()
{
    Node<T>* p = m_head->next;
    while (p != nullptr)
    {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

//获取单链表的长度，时间复杂度为O(1)
template <class T>
int LinkList<T>::ListLength()
{
    return m_length;
}

//判断单链表是否为空，时间复杂度为O(1)
template <class T>
bool LinkList<T>::Empty()
{
    if (m_head->next == nullptr) //单链表为空（如果是不带头结点的单链表则用if(m_head == nullptr）来判断是否为空）
    {
        return true;
    }
    return false;
}

//翻转单链表，时间复杂度为O(n)
template <typename T>
void LinkList<T>::ReverseList()
{
    if (m_length <= 1)
    {
        //如果顺序表中没有元素或者只有一个元素，那么就不用做任何操作
        return;
    }
    Node<T>* p = m_head->next->next;
    m_head->next->next = nullptr;
    Node<T>* ptmp;
    while (p != nullptr)
    {
        ptmp = p;
        p = p->next;
        ptmp->next = m_head->next;
        m_head->next = ptmp;
    }
}

template <typename T>
LinkList<T>::~LinkList()
{
    Node<T>* p = m_head->next;
    Node<T>* ptmp;
    while (p != nullptr)
    {
        ptmp = p;
        p = p->next;
        delete ptmp;
    }
    delete m_head;
    m_head = nullptr;
    m_length = 0;
}

int main(int argc, char* argv[])
{
    LinkList<int> slinkobj;
    slinkobj.ListInsert(1, 12);
    slinkobj.ListInsert(1, 24);
    slinkobj.ListInsert(3, 48);
    slinkobj.ListInsert(2, 100);
    slinkobj.ListDelete(4);
    int eval = 0;
    slinkobj.GetElem(3, eval); //如果GetElem()返回true，则eval中保存着获取到的元素值
    slinkobj.DispList();
    slinkobj.ReverseList();
    slinkobj.DispList();
}
