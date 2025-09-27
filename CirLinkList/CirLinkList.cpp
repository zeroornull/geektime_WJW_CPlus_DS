//
// Created by xxp on 2025/1/17.
//
#include <iostream>
using namespace std;

template <typename T>
struct Node
{
    T data;
    Node<T>* next;
};

//单循环链表的定义
template <typename T>
class CirLinkList
{
public:
    CirLinkList(); //构造函数，参数可以有默认值
    ~CirLinkList(); //析构函数

public:
    bool ListInsert(int i, const T& e); //在第i个位置插入指定元素e
    bool ListDelete(int i); //删除第i个位置的元素

    bool GetElem(int i, T& e); //获得第i个位置的元素值
    int LocateElem(const T& e); //按元素值查找其在单循环链表中第一次出现的位置

    void DispList(); //输出单循环链表中的所有元素
    int ListLength(); //获取单循环链表的长度
    bool Empty(); //判断单循环链表是否为空


private:
    Node<T>* m_head; //头指针（指向链表第一个节点的指针，如果链表有头结点则指向头结点）
    int m_length; //单循环链表当前长度（当前有几个元素），为编写程序更加方便和提高程序运行效率而引入，但不是必须引入
};

//通过构造函数对单循环链表进行初始化
template <typename T>
CirLinkList<T>::CirLinkList()
{
    m_head = new Node<T>; //先创建一个头结点
    // m_head->next = nullptr;
    m_head->next = m_head;
    m_length = 0;
}

//在第i个位置（位置编号从1开始）插入指定元素e
template <typename T>
bool CirLinkList<T>::ListInsert(int i, const T& e)
{
    //判断插入位置i是否合法，i的合法值应该是1到length+1之间
    if (i < 1 || i > (m_length + 1))
    {
        cout << "元素" << e << "插入的位置" << i << "不合法，合法的位置是1到" << m_length + 1 << "之间!" << endl;
        return false;
    }
    Node<T>* p_curr = m_head;

    for (int j = 0; j < (i - 1); ++j)
    {
        p_curr = p_curr->next;
    }
    Node<T>* node = new Node<T>;
    node->data = e;
    node->next = p_curr->next;
    p_curr->next = node;
    cout << "成功在位置为" << i << "处插入元素" << e << "!" << endl;
    m_length++;
    return true;
}

//删除第i个位置的元素
template <typename T>
bool CirLinkList<T>::ListDelete(int i)
{
    if (m_length < 1)
    {
        cout << "当前单循环链表为空，不能删除任何数据!" << endl;
        return false;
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

//获得第i个位置的元素值
template<class T>
bool CirLinkList<T>::GetElem(int i, T& e)
{
    if (m_length < 1)
    {
        cout << "当前单循环链表为空，不能获取任何数据!" << endl;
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

//按元素值查找其在单循环链表中第一次出现的位置
template<class T>
int CirLinkList<T>::LocateElem(const T& e)
{
    Node<T>* p_curr = m_head;
    for (int i = 1; i <= m_length; ++i)
    {
        if (p_curr->next->data == e)
        {
            cout << "值为" << e << "的元素在单循环链表中第一次出现的位置为" << i << "!" << endl;
            return i;
        }
        p_curr = p_curr->next;
    }
    cout << "值为" << e << "的元素在单循环链表中没有找到!" << endl;
    return -1;  //返回-1表示查找失败
}

//输出单循环链表中的所有元素，时间复杂度为O(n)
template<class T>
void CirLinkList<T>::DispList()
{
    Node<T>* p = m_head->next;
    while (p != m_head) //这里采用while循环或者for循环书写都可以
    {
        cout << p->data << " ";  //每个数据之间以空格分隔
        p = p->next;
    }
    cout << endl; //换行
}

//获取单循环链表的长度，时间复杂度为O(1)
template<class T>
int  CirLinkList<T>::ListLength()
{
    return m_length;
}

//判断单循环链表是否为空，时间复杂度为O(1)
template<class T>
bool CirLinkList<T>::Empty()
{
    if (m_head->next == m_head) //单循环链表为空
    {
        return true;
    }
    return false;
}


//通过析构函数对单循环链表进行资源释放
template <typename T>
CirLinkList<T>::~CirLinkList()
{
    Node<T>* pnode = m_head->next;
    Node<T>* ptmp;
    while (pnode != m_head) //该循环负责释放数据节点
    {
        ptmp = pnode;
        pnode = pnode->next;

        delete ptmp;
    }
    delete m_head; //释放头结点
    m_head = nullptr; //非必须
    m_length = 0; //非必须
}

int main(int argc, char* argv[])
{
    // _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);//程序退出时检测内存泄漏并显示到“输出”窗口

    CirLinkList<int> slinkobj;
    slinkobj.ListInsert(1, 12);
    slinkobj.ListInsert(1, 24);
    slinkobj.ListInsert(3, 48);
    slinkobj.ListInsert(2, 100);
    slinkobj.DispList();

    slinkobj.ListDelete(4);

    int eval = 0;
    slinkobj.GetElem(3, eval); //如果GetElem()返回true，则eval中保存着获取到的元素值
    int findvalue = 100; //在单循环链表中要找的元素值
    slinkobj.LocateElem(findvalue);
    slinkobj.DispList();
    cout << "单循环链表的长度为：" << slinkobj.ListLength() << endl;

    return 0;
}
