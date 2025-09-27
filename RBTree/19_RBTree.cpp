//
// Created by xxp on 2025/2/4.
//
#include <iostream>

#pragma warning (disable: 4996)
using namespace std;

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

template <typename T>
class RBTree
{
public:
    RBTree()
    {
        root = nullptr;
    }

    ~RBTree()
    {
        ReleaseNode(root);
    }

private:
    void ReleaseNode(RBNode<T>* pnode)
    {
        ReleaseNode(pnode->leftChild);
        ReleaseNode(pnode->rightChild);
        delete pnode;
    }

private:
    RBNode<T>* root; //树根指针
};
int main()
{
    // _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);//程序退出时检测内存泄漏并显示到“输出”窗口


    return 0;
}