//
// Created by xxp on 2025/2/4.
//
#include <iostream>
#include <cassert>

#pragma warning (disable: 4996)
using namespace std;

//链式队列中每个节点的定义
template <typename T> //T代表数据元素的类型
struct QueueNode
{
    T data; //数据域，存放数据元素
    QueueNode<T>* next; //指针域，指向下一个同类型（和本节点类型相同）节点
};

//链式队列的定义
template <typename T> //T代表数组中元素的类型
class LinkQueue
{
public:
    LinkQueue(); //构造函数，参数可以有默认值
    ~LinkQueue(); //析构函数

public:
    bool EnQueue(const T& e); //入队列（增加数据）
    bool DeQueue(T& e); //出队列（删除数据）
    bool GetHead(T& e); //读取队头元素，但该元素并没有出队列而是依旧在队列中

    void DispList(); //输出链式队列中的所有元素
    int ListLength(); //获取链式队列的长度（实际拥有的元素数量）

    bool IsEmpty(); //判断链式队列是否为空

private:
    QueueNode<T>* m_front; //头指针（指向头结点），这一端允许出队（删除）
    QueueNode<T>* m_rear; //专门引入尾指针以方便入队（插入）操作
    int m_length; //记录长度，方便获取长度
};

//通过构造函数对链式队列进行初始化
template <typename T>
LinkQueue<T>::LinkQueue()
{
    m_front = new QueueNode<T>; //先创建一个头结点
    m_front->next = nullptr;
    m_rear = m_front;
    m_length = 0;

    //若不带头节点的链式队列初始化代码应该如下，供参考
    /*m_front = nullptr;
    m_rear = nullptr;*/
}

//通过析构函数对链式队列进行资源释放
template <typename T>
LinkQueue<T>::~LinkQueue()
{
    QueueNode<T>* pnode = m_front->next;
    QueueNode<T>* ptmp;
    while (pnode != nullptr) //该循环负责释放数据节点
    {
        ptmp = pnode;
        pnode = pnode->next;
        delete ptmp;
    }
    delete m_front; //释放头结点
    m_front = m_rear = nullptr; //非必须
    m_length = 0; //非必须
}

//入队列（增加数据），也就是从队尾增加数据
template <typename T>
bool LinkQueue<T>::EnQueue(const T& e)
{
    QueueNode<T>* node = new QueueNode<T>;
    node->data = e;
    node->next = nullptr;

    m_rear->next = node; //新节点插入到m_rear后面
    m_rear = node; //更新队列尾指针

    m_length++;
    return true;
}

//出队列（删除数据），也就是删除队头数据
template <typename T>
bool LinkQueue<T>::DeQueue(T& e)
{
    if (IsEmpty() == true)
    {
        cout << "当前链式队列为空，不能进行出队操作!" << endl;
        return false;
    }

    QueueNode<T>* p_willdel = m_front->next;
    e = p_willdel->data;

    m_front->next = p_willdel->next;
    if (m_rear == p_willdel) //队列中只有一个元素节点（被删除后，整个队列就为空了）
        m_rear = m_front; //设置队列为空(尾指针指向头指针)

    delete p_willdel;
    m_length--;
    return true;
}

//读取队头元素，但该元素并没有出队列而是依旧在队列中
template <typename T>
bool LinkQueue<T>::GetHead(T& e)
{
    if (IsEmpty() == true)
    {
        cout << "当前链式队列为空，不能读取队头元素!" << endl;
        return false;
    }

    e = m_front->next->data;
    return true;
}

//输出链式队列中的所有元素，时间复杂度为O(n)
template <class T>
void LinkQueue<T>::DispList()
{
    QueueNode<T>* p = m_front->next;
    while (p != nullptr)
    {
        cout << p->data << " "; //每个数据之间以空格分隔
        p = p->next;
    }
    cout << endl; //换行
}

//获取链式队列的长度（实际拥有的元素数量），时间复杂度为O(1)
template <class T>
int LinkQueue<T>::ListLength()
{
    return m_length;
}

//判断链式队列是否为空，时间复杂度为O(1)
template <class T>
bool LinkQueue<T>::IsEmpty()
{
    if (m_front == m_rear) //当然，换一种判断方式也行：if(m_front->next == nullptr) return true;
    {
        return true;
    }
    return false;
}

//------------------------------------
//红黑树中每个节点的定义
template <typename T> //T代表数据元素的类型
struct RBNode
{
    T data;
    RBNode *leftChild, //左子节点指针
           *rightChild, //右子节点指针
           *parentNd; //父节点指针，引入方便操作

    bool isRed; //是否是红色节点，true：是，false：不是（而是黑色节点）
};

//红黑树的定义
template <typename T>
class RBTree
{
public:
    RBTree() //构造函数
    {
        root = nullptr;
    }

    ~RBTree() //析构函数
    {
        ReleaseNode(root);
    }

    //层序遍历二叉树，方便显示
    void levelOrder()
    {
        levelOrder(root);
    }

    //获取某个节点的高度（根高度为1，往下高度依次+1），用于显示节点时换行的目的
    int getNodeLevel(RBNode<T>* tNode)
    {
        int icurlvl = 0;
        while (tNode != nullptr)
        {
            tNode = tNode->parentNd;
            icurlvl++;
        }
        return icurlvl;
    }

    void levelOrder(RBNode<T>* tNode)
    {
        if (tNode != nullptr)
        {
            RBNode<T>* tmpnode;
            LinkQueue<RBNode<T>*> lnobj;
            lnobj.EnQueue(tNode);
            int currdislvl = 1;
            const char* pr = "[红]";
            const char* pb = "[黑]";
            char* ptmp;
            while (!lnobj.IsEmpty())
            {
                lnobj.DeQueue(tmpnode);
                int lvl = getNodeLevel(tmpnode);
                if (lvl != currdislvl)
                {
                    currdislvl = lvl;
                    cout << endl;
                }
                if (tmpnode->isRed == false)
                {
                    ptmp = (char*)pb;
                }
                else
                {
                    ptmp = (char*)pr;
                }
                cout << tmpnode->data << ptmp << "      ";
                if (tmpnode->leftChild != nullptr)
                    lnobj.EnQueue(tmpnode->leftChild);
                if (tmpnode->rightChild != nullptr)
                    lnobj.EnQueue(tmpnode->rightChild);
            }
        }
    }

    //插入元素
    void InsertElem(const T& e) //不可以指定插入位置，程序内部会自动确定插入位置
    {
        InsertElem(root, e);
    }

    void InsertElem(RBNode<T>*& tNode, const T& e) //注意第一个参数类型
    {
        RBNode<T>* point = tNode;
        RBNode<T>* parent = nullptr;
        while (point != nullptr)
        {
            if (e == point->data)
                return;
            parent = point;
            if (e > point->data)
                point = point->rightChild;
            else
                point = point->leftChild;
        }
        point = new RBNode<T>;
        point->data = e;
        point->leftChild = nullptr;
        point->rightChild = nullptr;
        point->parentNd = nullptr;
        point->isRed = true;
        if (parent == nullptr)
        {
            point->isRed = false;
            tNode = point;
            return;
        }
        if (e > parent->data)
            parent->leftChild = point;
        else
            parent->leftChild = point;
        point->parentNd = parent;
        if (parent->isRed == false)
            return;
        BalanceTune(point, parent);
        root->isRed = false;
    }

    void BalanceTune(RBNode<T>* point, RBNode<T>* parent) //point：当前节点。parent：当前节点的父节点
    {
        RBNode<T>* parentBroNode = nullptr; //叔叔节点，有为空的可能性，此时表示没叔叔节点
        RBNode<T>* grandFatherNode = nullptr; //爷爷节点，不会为空的，因为父亲节点为红色，红色不能做根，所以至少都是根节点做爷爷节点。
        while (true)
        {
            parentBroNode = (parent->parentNd != nullptr) ? (getBrotherNode(parent)) : nullptr;
            grandFatherNode = point->parentNd->parentNd; //爷爷
            if (grandFatherNode == nullptr)
                break;
            if (parentBroNode != nullptr && parentBroNode->isRed == true)
            {
                parent->isRed = false;
                parentBroNode->isRed = false;
                grandFatherNode->isRed = true;
                if (grandFatherNode == root)
                    break;
                point = grandFatherNode;
                parent = point->parentNd;
                if (parent == nullptr)
                {
                    assert(false);
                }
                if (parent->isRed == false)
                    break;
                continue;
            }
            RBNode<T>* gff = grandFatherNode->parentNd;
            int sign = 0;
            if (gff != nullptr)
            {
                if (gff->leftChild == grandFatherNode)
                    sign = 1;
                else
                    sign = 2;
            }
            if (grandFatherNode->leftChild == parent)
            {
                if (parent->leftChild == point)
                {
                    RotateRight(grandFatherNode);
                }
                else
                {
                    RotateLeftRight(grandFatherNode);
                }
                grandFatherNode->isRed = false;
                grandFatherNode->rightChild->isRed = true;
            }
            else
            {
                if (parent->rightChild == point)
                {
                    RotateLeft(grandFatherNode);
                }
                else
                {
                    RotateRightLeft(grandFatherNode);
                }
                grandFatherNode->isRed = false;
                grandFatherNode->leftChild->isRed = true;
            }
            if (gff == nullptr)
            {
                root = grandFatherNode;
            }
            else if (sign == 1)
            {
                gff->leftChild = grandFatherNode;
            }
            else if (sign == 2)
            {
                gff->rightChild = grandFatherNode;
            }
            break;
        }
        return;
    }

    //获取兄弟节点指针
    RBNode<T>* getBrotherNode(RBNode<T>* p)
    {
        if (p->parentNd->leftChild == p)
            return p->parentNd->rightChild;
        return p->parentNd->leftChild;
    }

    //左旋转（代码与AVL左旋其实是一样的，但要注意parent指针的设置）
    void RotateLeft(RBNode<T>*& pointer) //注意参数类型
    {
        //     4      -----左旋----             6
        //  /      \                         /     \
        // 3        6                     4         7
        //         /   \                 /  \
        //        5     7              3     5
        RBNode<T>* ptmproot = pointer;
        pointer = ptmproot->rightChild;
        pointer->parentNd = ptmproot->parentNd;
        ptmproot->rightChild = pointer->leftChild;
        if (pointer->leftChild)
            pointer->leftChild->parentNd = ptmproot; //设置5的父亲是4

        pointer->leftChild = ptmproot; //让6的左孩子指向4
        ptmproot->parentNd = pointer; //设置4的父亲是6
    }

    //右旋转
    void RotateRight(RBNode<T>*& pointer) //注意参数类型
    {
        //         6      -----右旋----             4
        //     /      \                          /     \
        //    4        7                        3       6
        //  /   \                                      /  \
        // 3     5                                    5    7
        RBNode<T>* ptmproot = pointer; //让ptmproot指向6

        pointer = ptmproot->leftChild; //让pointer指向4
        pointer->parentNd = ptmproot->parentNd; //设置4的父亲指向6的父亲

        ptmproot->leftChild = pointer->rightChild; //让6的左孩子不再指向4，而是指向5
        if (pointer->rightChild)
            pointer->rightChild->parentNd = ptmproot; //设置5的父亲是6

        pointer->rightChild = ptmproot; //让4的右孩子指向6
        ptmproot->parentNd = pointer; //设置6的父亲是4
    }

    //先左后右旋转
    void RotateLeftRight(RBNode<T>*& pointer)
    {
        //如下图不全，只是示意，不要按照这个图写代码否则会造成代码出现bug
        //      6      -----先左旋----    6       -----再右旋----    5
        //   /      \                   /   \                      /    \
        //  4        7                 5     7                    4      6
        //    \                       /                                    \
        //     5                     4                                      7

        RBNode<T>* ptmproot = pointer; //让ptmproot指向6
        RBNode<T>* ptmproot_lf = ptmproot->leftChild; //让ptmproot_lf指向4
        pointer = ptmproot_lf->rightChild; //让pointer指向5，5是旋转后最终的根
        RBNode<T>* orgparent = ptmproot->parentNd; //把老父亲保存起来，后面要用
        //先左旋转
        ptmproot->leftChild = pointer; //6的左孩子指向5,其实后面会覆盖，所以这个赋值其实没用，但为了醒目清晰，就留着了
        pointer->parentNd = ptmproot; //5的父亲指向6，上行没啥用，所以这行其实也没啥用

        ptmproot_lf->rightChild = pointer->leftChild; //4的右孩子指向5的左孩子
        if (pointer->leftChild)
            pointer->leftChild->parentNd = ptmproot_lf; //5的左孩子的父亲指向4

        pointer->leftChild = ptmproot_lf; //5的左孩子指向4
        ptmproot_lf->parentNd = pointer; //4的父亲指向5

        //再右旋转
        ptmproot->leftChild = pointer->rightChild; //6的左孩子指向5的右孩子
        if (pointer->rightChild)
            pointer->rightChild->parentNd = ptmproot; //5的右孩子的父亲指向6

        pointer->rightChild = ptmproot; //5的右孩子指向6
        ptmproot->parentNd = pointer; //6的父亲指向5

        //再处理根节点的父亲指向
        pointer->parentNd = orgparent;
    }

    //先右后左旋转
    void RotateRightLeft(RBNode<T>*& pointer)
    {
        //      6     -----先右旋----     6       -----再左旋----     7
        //   /     \                   /     \                      /    \
        //  4        8                4       7                    6      8
        //          /                           \                 /
        //         7                             8               4
        RBNode<T>* ptmproot = pointer; //让ptmproot指向6
        RBNode<T>* ptmproot_rg = ptmproot->rightChild; //让ptmproot_rg指向8
        pointer = ptmproot_rg->leftChild; //让pointer指向7，7是旋转后最终的根
        RBNode<T>* orgparent = ptmproot->parentNd; //把老父亲保存起来，后面要用

        //先右旋转
        ptmproot->rightChild = pointer; //6的右孩子指向7,其实后面会覆盖，所以这个赋值其实没用，但为了醒目清晰，就留着了
        pointer->parentNd = ptmproot; //7的父亲指向6，上行没啥用，所以这行其实也没啥用
        ptmproot_rg->leftChild = pointer->rightChild; //8的左孩子指向7的右孩子
        if (pointer->rightChild)
            pointer->rightChild->parentNd = ptmproot_rg; //7的右孩子的父亲指向7
        pointer->rightChild = ptmproot_rg; //7的右孩子指向8
        ptmproot_rg->parentNd = pointer; //8的父亲指向7

        //再左旋转
        ptmproot->rightChild = pointer->leftChild; //6的右孩子指向7的左孩子
        if (pointer->leftChild)
            pointer->leftChild->parentNd = ptmproot; //7的左孩子的父亲指向6

        pointer->leftChild = ptmproot; //7的左孩子指向6
        ptmproot->parentNd = pointer; //6的父亲指向7

        //再处理根节点的父亲指向
        pointer->parentNd = orgparent;
    }

private:
    void ReleaseNode(RBNode<T>* pnode)
    {
        if (pnode != nullptr)
        {
            ReleaseNode(pnode->leftChild);
            ReleaseNode(pnode->rightChild);
        }
        delete pnode;
    }

private:
    RBNode<T>* root; //树根指针
};
//--------------------------------
int main()
{
    // _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);//程序退出时检测内存泄漏并显示到“输出”窗口

    RBTree<int> myrbtr;
    int array[] = { 60,25,90,23,49,86,100,34,58,59,80 };
    int acount = sizeof(array) / sizeof(int);
    for (int i = 0; i < acount; ++i)
    {
        myrbtr.InsertElem(array[i]);
    }
    myrbtr.levelOrder();


    return 0;
}
