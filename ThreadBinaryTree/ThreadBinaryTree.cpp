//
// Created by xxp on 2025/1/30.
//
#include <cstdint>
#include <iostream>
#pragma warning (disable: 4996)
using namespace std;

//树中每个节点的定义
template <typename T> //T 代表数据元素的类型
struct BinaryTreeNode
{
    T data;
    BinaryTreeNode *leftChild, *rightChild;
    int8_t leftTag, rightTag;
};

template <typename T>
class ThreadBinaryTree
{
public:
    ThreadBinaryTree();
    ~ThreadBinaryTree();

public:
    void CreateBTreeAccordPT(char* pstr);

private:
    void CreateBTreeAccordPTRecu(BinaryTreeNode<T>*& tnode, char*& pstr);

public:
    void CreateThreadInBTreeAccordIO();

private:
    void CreateThreadInBTreeAccordIO(BinaryTreeNode<T>*& tnode, BinaryTreeNode<T>*& pre);

public:
    void CreateThreadInBTreeAccordPO();

private:
    void CreateThreadInBTreeAccordPO(BinaryTreeNode<T>*& tnode, BinaryTreeNode<T>*& pre);

public:
    BinaryTreeNode<T>* GetFirst_IO()
    {
        return GetFirst_IO(root);
    }

    BinaryTreeNode<T>* GetFirst_IO(BinaryTreeNode<T>* root)
    {
        if (root == nullptr)
        {
            return nullptr;
        }
        BinaryTreeNode<T>* tmpnode = root;
        while (tmpnode->leftTag == 0)
        {
            tmpnode = tmpnode->leftChild;
        }
        return tmpnode;
    }

    BinaryTreeNode<T>* GetLast_IO()
    {
        return GetLast_IO(root);
    }

    BinaryTreeNode<T>* GetLast_IO(BinaryTreeNode<T>* root)
    {
        if (root == nullptr)
            return nullptr;
        BinaryTreeNode<T>* tmpnode = root;
        while (tmpnode->rightTag == 0)
        {
            tmpnode = tmpnode->rightChild;
        }
        return tmpnode;
    }

    BinaryTreeNode<T>* GetNextPoint_IO(BinaryTreeNode<T>* currnode)
    {
        if (currnode == nullptr)
            return nullptr;
        if (currnode->rightTag == 1)
            return currnode->rightChild;
        return GetFirst_IO(currnode->rightChild);
    }

    BinaryTreeNode<T>* GetPriorPoint_IO(BinaryTreeNode<T>* currnode)
    {
        if (currnode == nullptr)
            return nullptr;
        if (currnode->leftTag == 1)
            return currnode->leftChild;
        return GetLast_IO(currnode->leftChild);
    }

    BinaryTreeNode<T>* GetNextPoint_PO(BinaryTreeNode<T>* currnode)
    {
        if (currnode == nullptr)
            return nullptr;
        if (currnode->rightTag == 1)
            return currnode->rightChild;
        if (currnode->leftTag == 0)
            return currnode->leftChild;
        return currnode->rightChild;
    }

    BinaryTreeNode<T>* GetPriorPoint_PO(BinaryTreeNode<T>* currnode)
    {
        if (currnode == nullptr)
            return nullptr;

        // 如果有左子树且左子树已经线索化（leftTag == 1），返回左子树的最右节点
        if (currnode->leftTag == 1)
            return currnode->leftChild;

        // 情况 (2) 如果是左孩子，前趋节点是父节点
        if (currnode->leftTag == 0) {
            BinaryTreeNode<T>* parent = currnode->parent; // 假设你有父指针
            if (parent != nullptr && parent->leftChild == currnode)
                return parent;
        }

        // 如果是右孩子，前趋节点是左兄弟子树中的最后一个节点
        if (currnode->rightTag == 0) {
            // 向左兄弟这棵子树找到最后一个被访问的节点
            BinaryTreeNode<T>* leftSibling = currnode->leftChild;
            if (leftSibling) {
                // 寻找左兄弟子树的最右节点（即最后一个节点）
                while (leftSibling->rightTag == 0)
                    leftSibling = leftSibling->rightChild;
                return leftSibling;
            }
        }

        // 默认返回父节点
        return currnode->parent;
    }
    BinaryTreeNode<T>* GetPriorPoint_POSTO(BinaryTreeNode<T>* currnode)
    {
        if (currnode == nullptr)
            return nullptr;

        // 如果当前节点是左子树的根节点，则没有前趋节点
        if (currnode->leftTag == 1 && currnode->rightTag == 1)
            return currnode->parent;

        // 如果有右子树并且右子树已经线索化，返回右子树的最左节点
        if (currnode->rightTag == 1)
            return currnode->rightChild;

        // 如果是左孩子，前趋节点是父节点
        if (currnode->leftTag == 0) {
            BinaryTreeNode<T>* parent = currnode->parent; // 假设你有父指针
            if (parent != nullptr && parent->leftChild == currnode)
                return parent;
        }

        // 如果是右孩子，前趋节点是左兄弟子树中的最后一个节点
        if (currnode->rightTag == 0) {
            // 向左兄弟这棵子树找到最后一个被访问的节点
            BinaryTreeNode<T>* leftSibling = currnode->leftChild;
            if (leftSibling) {
                // 寻找左兄弟子树的最右节点（即最后一个节点）
                while (leftSibling->rightTag == 0)
                    leftSibling = leftSibling->rightChild;
                return leftSibling;
            }
        }

        // 默认返回父节点
        return currnode->parent;
    }


    void inOrder_Org()
    {
        inOrder_Org(root);
    }

    void inOrder_Org(BinaryTreeNode<T>* tNode)
    {
        if (tNode == nullptr)
        {
            if (tNode->leftTag == 0)
            {
                inOrder_Org(tNode->leftChild);
            }
            cout << (char)tNode->data << " ";
            if (tNode->rightTag == 0)
                inOrder_Org(tNode->rightChild);
        }
    }

    void inOrder_IO()
    {
        inOrder_IO(root);
    }

    void inOrder_IO(BinaryTreeNode<T>* tNode)
    {
        BinaryTreeNode<T>* tmpNode = GetFirst_IO(tNode);
        while (tmpNode != nullptr)
        {
            cout << (char)tmpNode->data << " ";
            tmpNode = GetNextPoint_IO(tmpNode);
        }
    }

    void revInOrder_IO()
    {
        revInOrder_IO(root);
    }

    void revInOrder_IO(BinaryTreeNode<T>* tNode)
    {
        BinaryTreeNode<T>* tmpNode = GetLast_IO(tNode);
        while (tmpNode != nullptr)
        {
            cout << (char)tmpNode->data << " ";
            tmpNode = GetPriorPoint_IO(tmpNode);
        }
    }

    BinaryTreeNode<T>* SearchElem_IO(const T& e)
    {
        return SearchElem_IO(root, e);
    }

    BinaryTreeNode<T>* SearchElem_IO(BinaryTreeNode<T>* tNode, const T& e)
    {
        if (tNode == nullptr)
            return nullptr;
        if (tNode->data == e)
        {
            return tNode;
        }
        BinaryTreeNode<T>* tmpNode = GetFirst_IO(tNode);
        while (tmpNode != nullptr)
        {
            if (tmpNode->data == e)
                return tmpNode;
            tmpNode = GetNextPoint_IO(tmpNode);
        }
        return nullptr;
    }
    BinaryTreeNode<T>* SearchElem_PO(const T& e)
    {
        return SearchElem_PO(root,e);
    }

    BinaryTreeNode<T>* SearchElem_PO(BinaryTreeNode<T>* tNode, const T& e)
    {
        if (tNode == nullptr)
            return nullptr;
        BinaryTreeNode<T>* tmpNode = root;
        while (tmpNode!=nullptr)
        {
            if (tmpNode->data == e)
            {
                return tmpNode;
            }
            tmpNode = GetNextPoint_PO(tmpNode);
        }
        return nullptr;
    }
    BinaryTreeNode<T>* SearchElem_POSTO(const T& e)
    {
        return SearchElem_POSTO(root,e);
    }

    BinaryTreeNode<T>* SearchElem_POSTO(BinaryTreeNode<T>* tNode, const T& e)
    {
        if (tNode == nullptr)
            return nullptr;
        BinaryTreeNode<T> * tmpNode = root;
        while (tmpNode!=nullptr)
        {
            if (tmpNode->data == e)
                return tmpNode;
            tmpNode = GetPriorPoint_POSTO(tmpNode);
        }
        return nullptr;
    }
private:
    void ReleaseNode(BinaryTreeNode<T>* pnode);
private:
    BinaryTreeNode<T>* root; //树根指针

};
//构造函数
template<class T>
ThreadBinaryTree<T>::ThreadBinaryTree()
{
    root = nullptr;
}
//析构函数
template<class T>
ThreadBinaryTree<T>::~ThreadBinaryTree()
{
    ReleaseNode(root);
};
//释放二叉树节点
template<class T>
void ThreadBinaryTree<T>::ReleaseNode(BinaryTreeNode<T>* pnode)
{
    if (pnode != nullptr)
    {
        if (pnode->leftTag == 0)
            ReleaseNode(pnode->leftChild); //只有真的需要delete的节点，才会递归调用ReleaseNode
        if (pnode->rightTag == 0)
            ReleaseNode(pnode->rightChild); //只有真的需要delete的节点，才会递归调用ReleaseNode
    }
    delete pnode;
}
//利用扩展二叉树的前序遍历序列来创建一棵二叉树
template<class T>
void ThreadBinaryTree<T>::CreateBTreeAccordPT(char* pstr)
{
    CreateBTreeAccordPTRecu(root, pstr);
}
//利用扩展二叉树的前序遍历序列创建二叉树的递归函数
template<class T>
void ThreadBinaryTree<T>::CreateBTreeAccordPTRecu(BinaryTreeNode<T>*& tnode, char*& pstr)
{
	if (*pstr == '#')
	{
		tnode = nullptr;
	}
	else
	{
		tnode = new BinaryTreeNode<T>; //创建根节点
		tnode->leftTag = tnode->rightTag = 0; //标志先给0
		tnode->data = *pstr;
		CreateBTreeAccordPTRecu(tnode->leftChild, ++pstr); //创建左子树
		CreateBTreeAccordPTRecu(tnode->rightChild, ++pstr);//创建右子树
	}
}

//在二叉树中根据中序遍历序列创建线索
template<class T>
void ThreadBinaryTree<T>::CreateThreadInBTreeAccordIO()
{
	BinaryTreeNode<T>* pre = nullptr;  //记录当前所指向的节点的前趋节点（刚开始的节点没有前趋，所以设置为nullptr）

	CreateThreadInBTreeAccordIO(root, pre);

	//注意处理最后一个节点的右孩子，因为这个右孩子还没处理
	pre->rightChild = nullptr; //这里之所以直接给nullptr，是因为中序遍历访问顺序是左根右，所以最后一个节点不可能有右孩子，否则最后一个访问的节点就会是他的右孩子。其实就算不执行这句，pre->rightChild也已经是等于nullptr的了。
	pre->rightTag = 1; //线索化
}

template<class T>
void ThreadBinaryTree<T>::CreateThreadInBTreeAccordIO(BinaryTreeNode<T>*& tnode, BinaryTreeNode<T>*& pre)
{
	if (tnode == nullptr)
		return;

	//中序遍历序列（左根右），递归顺序非常类似于中序遍历
	CreateThreadInBTreeAccordIO(tnode->leftChild, pre);

	if (tnode->leftChild == nullptr) //找空闲的指针域进行线索化
	{
		tnode->leftTag = 1; //线索
		tnode->leftChild = pre;  //如果leftChild ==nullptr，说明该节点没有前趋节点
	}

	//这个前趋节点的后继节点肯定是当前这个节点tnode
	if (pre != nullptr && pre->rightChild == nullptr)
	{
		pre->rightTag = 1; //线索
		pre->rightChild = tnode;
	}
	pre = tnode; //前趋节点指针指向当前节点

	CreateThreadInBTreeAccordIO(tnode->rightChild, pre);
}

//在二叉树中根据前序遍历序列创建线索
template<class T>
void ThreadBinaryTree<T>::CreateThreadInBTreeAccordPO()
{
	BinaryTreeNode<T>* pre = nullptr;
	CreateThreadInBTreeAccordPO(root, pre);
	pre->rightChild = nullptr;
	pre->rightTag = 1;
}
template<class T>
void ThreadBinaryTree<T>::CreateThreadInBTreeAccordPO(BinaryTreeNode<T>*& tnode, BinaryTreeNode<T>*& pre)
{
	if (tnode == nullptr)
		return;

	//前遍历序列（根左右），递归顺序非常类似于前序遍历
	if (tnode->leftChild == nullptr) //找空闲的指针域进行线索化
	{
		tnode->leftTag = 1; //线索
		tnode->leftChild = pre;  //如果leftChild ==nullptr，说明该节点没有前趋节点
	}

	//这个前趋节点的后继节点肯定是当前这个节点tnode
	if (pre != nullptr && pre->rightChild == nullptr)
	{
		pre->rightTag = 1; //线索
		pre->rightChild = tnode;
	}
	pre = tnode; //前趋节点指针指向当前节点

	if (tnode->leftTag == 0) //当leftChild是真正的子节点而不是线索化后的前趋节点时
		CreateThreadInBTreeAccordPO(tnode->leftChild, pre);

	if (tnode->rightTag == 0) //当rightChild是真正的子节点而不是线索化后的后继趋节点时
		CreateThreadInBTreeAccordPO(tnode->rightChild, pre);
}


int main()
{
	// _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);//程序退出时检测内存泄漏并显示到“输出”窗口

	ThreadBinaryTree<int> mythreadtree;
	mythreadtree.CreateBTreeAccordPT((char*)"ABD#G##EH###C#F##");  //利用扩展二叉树的前序遍历序列创建二叉树
	//对二叉树进行线索化(根据中序遍历序列创建线索)
	mythreadtree.CreateThreadInBTreeAccordIO();
	//mythreadtree.CreateThreadInBTreeAccordPO();

	//--------------------
	mythreadtree.inOrder_Org(); //传统中序递归遍历
	cout << endl;
	mythreadtree.inOrder_IO();
	cout << endl;
	mythreadtree.revInOrder_IO();
	cout << endl;

	//--------------------
	int val = 'B';
	BinaryTreeNode<int>* p = mythreadtree.SearchElem_IO(val);
	if (p != nullptr)
	{
		cout << "找到了值为" << (char)val << "的节点" << endl;

		//顺便找下后继和前趋节点
		BinaryTreeNode<int>* nx = mythreadtree.GetNextPoint_IO(p);
		if (nx != nullptr)
			cout << "后继节点值为" << (char)nx->data << "。" << endl;

		BinaryTreeNode<int>* pr = mythreadtree.GetPriorPoint_IO(p);
		if (pr != nullptr)
			cout << "前趋节点值为" << (char)pr->data << "。" << endl;

	}
	else
		cout << "没找到值为" << (char)val << "的节点" << endl;

	return 0;
}
