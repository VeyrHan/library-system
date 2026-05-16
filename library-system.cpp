/*------------《C++程序设计》课程设计--------*/
/*-------------------------------------------
课计题目：图书管理系统的设计与实现

团队成员： 成员：孙玉涵   主要完成课计的Book、User、LibrarySystem类名部分
                                    addBook、deleteBook、modifyBook、queryByTitle()、queryByAuthor()、
                                    browseBookInfo()、sortByPrice()、saveToFile()、addMultipleBooks()、
                                    borrowBook()、returnBook()、findMostBorrowedBook()、countTotalBooks()、
                                    countLowStockBooks()、clearAllBooks()、displayMenu()函数名部分

          成员：刘颖     主要完成课计的checkUser()、registerUser()、processUserInput()、main()函数名部分

开发时间：2023年12月4日-2023年12月8日

课计主要简介：本项目主要是为了实现图书管理系统，主要包括16个函数模块，分别是denglu()，addBook()，deleteBook()…..。
            项目完成过程中主要运用了C/C++中的结构体、函数、条件语句、文件操作、字符串操作、指针、异常处理等基本知识点。
            本项目是由小组成员共同协作完成，其中第一个函数模块由孙玉涵完成，第二个函数模块由刘颖完成。


--------------------------------------------*/
/*-------完成人：孙玉涵-------*/

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream> // 包含头文件以支持文件操作
#include <cstring>  // 包含头文件以使用 strcmp()
#include <cstdio>   // 包含头文件以支持 std::fclose

using namespace std;

const int MAX_BOOKS = 1000; // 使用 const 定义常量表示书籍的最大数量为 1000
const int MAX_USERS = 100;  // 使用 const 定义常量表示用户的最大数量为 100

//表示图书信息
class Book
{
public:
    string name;          // 书籍名称，使用字符串类型
    string author;        // 作者名称，使用字符串类型
    double price;         // 书籍价格，使用双精度浮点数类型
    int quantity;         // 书籍数量，使用整数类型
    int borrowCount;      // 借出数量，使用整数类型

    Book() {}             // 默认构造函数

    Book(string name, string author, double price, int quantity)
    {
        //创建 Book 对象时进行初始化
        this->name = name;
        this->author = author;
        this->price = price;
        this->quantity = quantity;
        this->borrowCount = 0;
    }
};/*上述代码定义了一个包含两个构造函数的 Book 类。第一个构造函数是默认构造函数，不带参数，
    没有实际操作。第二个构造函数带有四个参数，用于在创建 Book 对象时进行初始化。*/

    //表示用户信息
class User
{
public:
    string username; // 用户名，使用字符串类型
    string password; // 密码，使用字符串类型

    User() {}        // 默认构造函数

    User(const string& username, const string& password)
    {
        //初始化
        this->username = username;
        this->password = password;
    }
};/*上述代码定义了一个包含两个构造函数的 User 类。第一个构造函数是默认构造函数，不带参数，
    没有实际操作。第二个构造函数带有两个参数，用于在创建 User 对象时进行初始化。
    其中，const string& 表示对输入参数进行常量引用，避免了无必要的拷贝操作。
    因为在函数内部不会修改这两个参数的值，所以使用常量引用可以提高效率和安全性。*/

    //管理图书馆系统
class LibrarySystem
{
private:
    //向量
    vector<Book> books;  // 存储图书信息
    vector<User> users;  // 存储用户信息

public:
    LibrarySystem() {}   // 默认构造函数

    //添加图书
    void addBook()
    {
        Book newBook;     // 创建一个新的图书对象
        cout << "请输入书名: ";
        cin.ignore();    // 清除输入缓冲区
        getline(cin, newBook.name);  // 读取书名并存入newBook对象
        cout << "请输入作者: ";
        getline(cin, newBook.author);  // 读取作者名并存入newBook对象
        cout << "请输入单价: ";
        cin >> newBook.price;   // 读取单价并存入newBook对象
        cout << "请输入数量: ";
        cin >> newBook.quantity;  // 读取数量并存入newBook对象
        newBook.borrowCount = 0;  // 初始化借出数量为0
        books.push_back(newBook);  // 将新的图书对象添加到图书列表中
        cout << "图书添加成功！" << endl;  // 输出添加成功的提示信息
    }/*上述代码定义了一个包含两个私有成员变量和一个公有方法的 LibrarySystem 类。
       私有成员变量包括 books 和 users，分别用于存储图书信息和用户信息。
       公有方法 addBook() 允许用户向图书馆系统中添加新的图书。
       在 addBook() 方法中，程序会依次提示用户输入书名、作者、单价和数量，
       并将这些信息存储到一个新创建的 Book 对象中，然后将该对象添加到 books 向量中，
       最后输出添加成功的提示信息。*/

       //删除图书
    void deleteBook()
    {
        if (books.empty())  // 如果图书馆中没有图书
        {
            cout << "图书馆中没有图书可供删除。" << endl;  // 输出提示信息
            return;  // 直接返回，不执行后续操作
        }
        string bookName;  // 用于存储用户输入的要删除的书名
        cout << "请输入要删除的书名: ";
        cin.ignore();  // 清除输入缓冲区
        getline(cin, bookName);  // 读取用户输入的书名
        auto it = find_if(books.begin(), books.end(), [&bookName](const Book& b)
            {
                return b.name == bookName;  // 使用lambda表达式查找书名与用户输入相匹配的图书
            });
        if (it != books.end())  // 如果找到了匹配的图书
        {
            books.erase(it);  // 从列表中删除找到的图书
            cout << "图书删除成功！" << endl;  // 输出删除成功的提示信息
        }
        else  // 如果未找到匹配的图书
        {
            cout << "未找到该书籍，无法删除。" << endl;  // 输出未找到图书的提示信息
        }
    }/*在 deleteBook() 方法中，首先检查图书馆中是否有图书，如果没有则输出相应提示并直接返回。
       然后要求用户输入要删除的书名，使用 find_if 算法和 lambda 表达式在 books 向量中查找匹配的图书。
       如果找到匹配的图书，则将其从向量中删除；如果未找到，则输出相应提示信息。*/

       //修改图书信息
    void modifyBook()
    {
        if (books.empty())  // 如果图书馆中没有图书
        {
            cout << "图书馆中没有图书可供修改。" << endl;  // 输出提示信息
            return;  // 直接返回，不执行后续操作
        }

        string bookName;  // 用于存储用户输入的要修改的书名
        cout << "请输入要修改的书名: ";  // 提示用户输入要修改的书名
        cin.ignore();  // 清除输入缓冲区
        getline(cin, bookName);  // 读取用户输入的书名

        auto it = find_if(books.begin(), books.end(), [&bookName](const Book& b)  // 使用 STL 中的 find_if 算法查找符合条件的图书
            {
                return b.name == bookName;  // 查找书名与用户输入相同的图书
            });

        if (it != books.end())  // 如果找到了符合条件的图书
        {
            cout << "请输入新的作者: ";  // 提示用户输入新的作者
            getline(cin, it->author);  // 读取用户输入的新的作者
            cout << "请输入新的单价: ";  // 提示用户输入新的单价
            cin >> it->price;  // 读取用户输入的新的单价
            cout << "请输入新的数量: ";  // 提示用户输入新的数量
            cin >> it->quantity;  // 读取用户输入的新的数量
            cout << "图书信息修改成功！" << endl;  // 输出操作成功的提示信息
        }
        else  // 如果未找到符合条件的图书
        {
            cout << "未找到该书籍，无法修改。" << endl;  // 输出提示信息
        }
    }/*在 modifyBook() 方法中，首先检查图书馆中是否有图书，如果没有则输出相应提示并直接返回。
       然后要求用户输入要修改的书名，使用 STL 中的 find_if 算法在 books 向量中查找符合条件的图书，
       如果找到则分别提示用户输入新的作者、新的单价和新的数量，并读取用户的输入，最后输出操作成功的提示信息。
       如果未找到符合条件的图书，则输出未找到该书籍的提示信息。*/

       //按书名查询图书
    void queryByTitle()
    {
        if (books.empty())  // 如果图书列表为空
        {
            cout << "图书馆中没有图书可供查询。" << endl;  // 输出相应提示信息
            return;  // 直接返回，不进行下面的操作
        }
        string bookName;  // 定义一个字符串变量用于存储用户输入的书名
        cout << "请输入要查询的书名: ";  // 提示用户输入要查询的书名
        cin.ignore();  // 忽略之前的回车符等无效字符
        getline(cin, bookName);  // 获取用户输入的书名，包括空格
        vector<Book> foundBooks;  // 定义一个 vector 用于存储包含该书名的图书
        for (const auto& book : books)  // 遍历图书列表
        {
            if (book.name == bookName)  // 如果某种图书的书名与用户输入的书名匹配
            {
                foundBooks.push_back(book);  // 将该图书添加到包含该书名的图书列表中
            }
        }
        if (foundBooks.empty())  // 如果包含该书名的图书列表为空
        {
            cout << "未找到包含该书名的书籍。" << endl;  // 输出相应提示信息
        }
        else  // 否则
        {
            cout << "包含该书名的书籍列表：" << endl;  // 输出包含该书名的图书列表的标题
            cout << "序号\t书名\t作者\t单价\t数量\t借阅次数" << endl;  // 输出表头信息
            for (int i = 0; i < foundBooks.size(); i++)  // 遍历包含该书名的图书列表并输出每种图书的信息
            {
                cout << i + 1 << "\t" << foundBooks[i].name << "\t"
                    << foundBooks[i].author << "\t" << foundBooks[i].price << "\t"
                    << foundBooks[i].quantity << "\t" << foundBooks[i].borrowCount << endl;
            }
        }
    }/*在函数内部，首先判断 books 列表是否为空，如果列表为空，则输出相应的提示信息并直接返回，不进行下面的操作。
       然后，定义一个名为 bookName 的字符串变量，用于存储用户输入的书名。
       使用 cout 输出提示信息，然后使用 cin.ignore() 忽略之前的回车符等无效字符，再通过 getline(cin, bookName) 获取用户输入的书名，包括空格。
       接着，定义一个名为 foundBooks 的 vector，用于存储包含该书名的图书。
       通过使用 for 循环遍历 books 列表中的每一本书，对每本书的书名进行检查，如果某种图书的书名与用户输入的书名匹配，则将其添加到 foundBooks 中。
       最后，通过判断 foundBooks 是否为空，来输出相应的提示信息或者列出包含该书名的图书列表及其详细信息。
       如果列表不为空，则输出列表标题和表头信息，并使用 for 循环遍历 foundBooks 列表并输出每种图书的序号、书名、作者、单价、数量和借阅次数等详细信息。*/

       //按作者查询图书
    void queryByAuthor()
    {
        if (books.empty())  // 如果图书馆中没有图书
        {
            cout << "图书馆中没有图书可供查询。" << endl;  // 输出提示信息
            return;  // 直接返回，不执行后续操作
        }
        string authorName;  // 用于存储用户输入的要查询的作者名
        cout << "请输入要查询的作者: ";
        cin.ignore();  // 清除输入缓冲区
        getline(cin, authorName);  // 读取用户输入的作者名
        vector<Book> foundBooks;  // 创建一个向量用于存储找到的匹配图书
        for (const auto& book : books)  // 遍历所有图书
        {
            if (book.author == authorName)  // 如果图书的作者与用户输入的作者名相同
            {
                foundBooks.push_back(book);  // 将该图书加入到找到的图书向量中
            }
        }
        if (foundBooks.empty())  // 如果没找到任何匹配的图书
        {
            cout << "未找到该作者的书籍。" << endl;  // 输出未找到图书的提示信息
        }
        else  // 如果找到了匹配的图书
        {
            cout << "该作者的书籍列表：" << endl;  // 输出找到图书的提示信息
            cout << "序号\t书名\t作者\t单价\t数量\t借阅次数" << endl;  // 输出表头
            for (int i = 0; i < foundBooks.size(); i++)  // 遍历所有找到的图书
            {
                cout << i + 1 << "\t" << foundBooks[i].name << "\t"
                    << foundBooks[i].author << "\t" << foundBooks[i].price << "\t"
                    << foundBooks[i].quantity << "\t" << foundBooks[i].borrowCount << endl;  // 输出该图书的详细信息
            }
        }
    }/*在 queryByAuthor() 方法中，首先检查图书馆中是否有图书，如果没有则输出相应提示并直接返回。
       然后要求用户输入要查询的作者名，遍历 books 向量中的所有图书，将作者名与用户输入作比较，
       如果匹配则将该图书加入到 foundBooks 向量中。如果未找到匹配的图书，则输出相应提示信息；
       否则输出找到图书的提示信息和表头，并遍历 foundBooks 向量输出每一本图书的详细信息。*/

       //浏览图书信息
    void browseBookInfo()
    {
        if (books.empty())  // 如果图书馆中没有图书
        {
            cout << "图书馆中没有图书可供浏览。" << endl;  // 输出提示信息
            return;  // 直接返回，不执行后续操作
        }
        cout << "图书馆中的所有图书信息：" << endl;  // 输出提示信息
        cout << "序号\t书名\t作者\t单价\t数量\t借阅次数" << endl;  // 输出表头
        for (int i = 0; i < books.size(); i++)  // 遍历所有图书
        {
            cout << i + 1 << "\t" << books[i].name << "\t"
                << books[i].author << "\t" << books[i].price << "\t"
                << books[i].quantity << "\t" << books[i].borrowCount << endl;  // 输出每本图书的详细信息
        }
    }/*在 browseBookInfo() 方法中，首先检查图书馆中是否有图书，如果没有则输出相应提示并直接返回。
       然后输出提示信息和表头，接着遍历 books 向量中的所有图书，输出每一本图书的详细信息，
       包括序号、书名、作者、单价、数量和借阅次数。*/

       //按价格排序
    void sortByPrice()
    {
        if (books.empty())  // 如果图书馆中没有图书
        {
            cout << "图书馆中没有图书可供排序。" << endl;  // 输出提示信息
            return;  // 直接返回，不执行后续操作
        }

        sort(books.begin(), books.end(), [](const Book& a, const Book& b)  // 使用 STL 中的 sort 算法按照图书价格排序
            {
                return a.price < b.price;  // 按照图书价格升序排序
            });

        cout << "按价格排序的图书列表：" << endl;  // 输出提示信息
        cout << "序号\t书名\t作者\t单价\t数量\t借阅次数" << endl;  // 输出表头信息
        for (int i = 0; i < books.size(); i++)  // 遍历排序后的图书列表
        {
            cout << i + 1 << "\t" << books[i].name << "\t"  // 输出图书序号、书名、作者、单价、数量和借阅次数
                << books[i].author << "\t" << books[i].price << "\t"
                << books[i].quantity << "\t" << books[i].borrowCount << endl;
        }
    }/*在 sortByPrice() 方法中，首先检查图书馆中是否有图书，如果没有则输出相应提示并直接返回。
       然后使用 STL 中的 sort 算法对 books 向量中的图书按照价格进行升序排序，然后输出按价格排序的图书列表，
       包括序号、书名、作者、单价、数量和借阅次数。*/

       //储存图书信息到文件
    void saveToFile()
    {
        ofstream outFile("library_books.txt");  // 创建一个名为 "library_books.txt" 的输出文件流对象
        if (outFile.is_open())  // 判断文件是否成功打开
        {
            for (const auto& book : books)  // 遍历图书列表中的每一本书
            {
                outFile << book.name << "," << book.author << ","
                    << book.price << "," << book.quantity << "," << book.borrowCount << "\n";  // 将每本书的信息写入文件中
            }
            outFile.close();  // 关闭文件流
            cout << "图书信息已成功保存到文件 library_books.txt 中。" << endl;  // 输出保存成功的提示信息
        }
        else  // 如果文件无法打开
        {
            cout << "无法打开文件进行保存。" << endl;  // 输出相应的提示信息
        }
    }/*在函数内部，通过创建一个名为 outFile 的输出文件流对象，来打开文件 "library_books.txt"。
       使用 if 语句判断文件是否成功打开，如果成功打开，则使用 for 循环遍历图书列表中的每一本书，
       并使用 outFile 将每本书的名称、作者、单价、数量和借阅次数等信息写入文件中，每本书的信息之间用逗号分隔，
       最后一个信息之后加上换行符。完成文件写入操作后，关闭文件流，并使用 cout 输出保存成功的提示信息。
       如果文件无法打开，则直接输出相应的提示信息。*/

       //批量添加图书
    void addMultipleBooks()
    {
        int numBooks;  // 定义一个整数变量用于存储要添加的图书数量
        cout << "请输入要添加的图书数量: ";  // 提示用户输入要添加的图书数量
        cin >> numBooks;  // 获取用户输入的图书数量

        for (int i = 0; i < numBooks; ++i)  // 使用循环按照用户指定的数量依次添加图书
        {
            cout << "添加第 " << i + 1 << " 本图书：" << endl;  // 输出当前要添加的图书的序号
            addBook();  // 调用添加图书的函数，进行图书的具体添加操作
        }
    }/*在函数内部，首先定义一个整数变量 numBooks，用于存储要添加的图书数量。
       使用 cout 输出提示信息，让用户输入要添加的图书数量。然后使用 cin 获取用户输入的图书数量。
       接下来，通过使用 for 循环，按照用户指定的数量依次添加图书。
       循环控制变量 i 初始化为 0，当 i 小于图书数量时执行循环体，每次循环结束后将 i 自增 1。
       在循环体内，使用 cout 输出当前要添加的图书的序号，方便用户知道当前添加的是第几本图书。
       然后调用 addBook() 函数，进行具体的图书添加操作。*/

       //借阅图书
    void borrowBook()
    {
        if (books.empty())  // 如果图书馆中没有图书
        {
            cout << "图书馆中没有图书可供借阅。" << endl;  // 输出提示信息
            return;  // 直接返回，不执行后续操作
        }

        string bookName;  // 用于存储用户输入的要借阅的书名
        cout << "请输入要借阅的书名: ";  // 提示用户输入要借阅的书名
        cin.ignore();  // 清除输入缓冲区
        getline(cin, bookName);  // 读取用户输入的书名

        auto it = find_if(books.begin(), books.end(), [&bookName](const Book& b)  // 使用 STL 中的 find_if 算法查找符合条件的图书
            {
                return b.name == bookName;  // 查找书名与用户输入相同的图书
            });

        if (it != books.end())  // 如果找到了符合条件的图书
        {
            if (it->quantity > 0)  // 如果该图书还有库存
            {
                it->quantity--;  // 库存减一
                it->borrowCount++;  // 借阅次数加一
                cout << "借阅成功！" << endl;  // 输出借阅成功的提示信息
            }
            else  // 如果该书已全部借出
            {
                cout << "该书籍已全部借出，无法借阅。" << endl;  // 输出提示信息
            }
        }
        else  // 如果未找到符合条件的图书
        {
            cout << "未找到该书籍，无法借阅。" << endl;  // 输出提示信息
        }
    }/*在 borrowBook() 方法中，首先检查图书馆中是否有图书，如果没有则输出相应提示并直接返回。
       然后要求用户输入要借阅的书名，使用 STL 中的 find_if 算法在 books 向量中查找符合条件的图书，
       如果找到则判断该图书的库存数量，如果有库存则将库存减一，借阅次数加一，并输出借阅成功的提示信息；
       如果库存为零，则输出该书籍已全部借出的提示信息。如果未找到符合条件的图书，则输出未找到该书籍的提示信息。*/

       //归还图书
    void returnBook()
    {
        if (books.empty())  // 如果图书馆中没有图书
        {
            cout << "图书馆中没有图书可供归还。" << endl;  // 输出提示信息
            return;  // 直接返回，不执行后续操作
        }

        string bookName;  // 用于存储用户输入的要归还的书名
        cout << "请输入要归还的书名: ";  // 提示用户输入要归还的书名
        cin.ignore();  // 清除输入缓冲区
        getline(cin, bookName);  // 读取用户输入的书名

        auto it = find_if(books.begin(), books.end(), [&bookName](const Book& b)  // 使用 STL 中的 find_if 算法查找符合条件的图书
            {
                return b.name == bookName;  // 查找书名与用户输入相同的图书
            });

        if (it != books.end())  // 如果找到了符合条件的图书
        {
            it->quantity++;  // 图书库存加一
            cout << "归还成功！" << endl;  // 输出归还成功的提示信息
        }
        else  // 如果未找到符合条件的图书
        {
            cout << "未找到该书籍，无法归还。" << endl;  // 输出提示信息
        }
    }/*在 returnBook() 方法中，首先检查图书馆中是否有图书，如果没有则输出相应提示并直接返回。
       然后要求用户输入要归还的书名，使用 STL 中的 find_if 算法在 books 向量中查找符合条件的图书，
       如果找到则将该图书的库存数量加一，并输出归还成功的提示信息。如果未找到符合条件的图书，则输出未找到该书籍的提示信息。*/

       //查找借阅次数最多的图书
    void findMostBorrowedBook()
    {
        if (books.empty())  // 判断图书馆是否为空
        {
            cout << "图书馆中没有图书可供查询。" << endl;  // 输出图书馆为空的提示信息
            return;  // 函数提前返回，结束执行
        }

        // 使用 max_element 函数找出借阅次数最多的图书
        auto mostBorrowedBook = max_element(books.begin(), books.end(),
            [](const Book& a, const Book& b)
            {
                return a.borrowCount < b.borrowCount;
            });

        cout << "借阅次数最多的图书信息如下：" << endl;
        cout << "书名：" << mostBorrowedBook->name << endl;
        cout << "作者：" << mostBorrowedBook->author << endl;
        cout << "单价：" << mostBorrowedBook->price << endl;
        cout << "数量：" << mostBorrowedBook->quantity << endl;
        cout << "借阅次数：" << mostBorrowedBook->borrowCount << endl;
    }/*在函数内部，首先通过使用 books.empty() 来判断图书馆是否为空，如果为空，则输出相应的提示信息并直接返回，结束函数执行。
       如果图书馆不为空，则使用 max_element 函数找出具有最大借阅次数的图书。
       该函数接受图书列表的开始和结束迭代器，以及一个比较函数作为参数。
       比较函数使用 lambda 表达式定义，比较两本书的借阅次数，返回借阅次数更大的书。
       找到借阅次数最多的图书后，使用 cout 输出相应的提示信息和图书的名称、作者、单价、数量和借阅次数等信息。*/

       //统计图书总数
    void countTotalBooks()
    {
        int total = 0;  // 初始化总图书数量为 0
        for (const auto& book : books)  // 遍历图书列表
        {
            total += book.quantity;  // 累加每种图书的数量到总图书数量中
        }
        cout << "图书馆中的总图书数量为: " << total << " 本。" << endl;  // 输出总图书数量
    }/*在函数内部，我们首先声明并初始化一个整数变量 total，用于存储总图书数量，并将其初始化为 0。
       然后，通过使用 for 循环遍历 books 列表中的每一本书。
       这里使用了 const auto& 来声明一个常量引用，以便在循环中访问每本书的属性。book 是一个表示图书的对象。
       在循环体内部，我们将每本书的数量 book.quantity 累加到 total 变量中，以计算总图书数量。
       最后，使用 cout 输出语句将结果打印到控制台，显示图书馆中的总图书数量。*/

       //统计库存不足的图书
    void countLowStockBooks()
    {
        vector<Book> lowStockBooks;  // 定义一个 vector 用于存储库存不足的图书
        for (const auto& book : books)  // 遍历图书列表
        {
            if (book.quantity <= 5)  // 如果某种图书的数量小于等于 5
            {
                lowStockBooks.push_back(book);  // 将该图书添加到库存不足的图书列表中
            }
        }
        if (lowStockBooks.empty())  // 如果库存不足的图书列表为空
        {
            cout << "图书馆中没有库存不足的图书。" << endl;  // 输出相应提示信息
        }
        else  // 否则
        {
            cout << "库存不足的图书列表：" << endl;  // 输出库存不足的图书列表的标题
            cout << "序号\t书名\t作者\t单价\t数量\t借阅次数" << endl;  // 输出表头信息
            for (int i = 0; i < lowStockBooks.size(); i++)  // 遍历库存不足的图书列表并输出每种图书的信息
            {
                cout << i + 1 << "\t" << lowStockBooks[i].name << "\t"
                    << lowStockBooks[i].author << "\t" << lowStockBooks[i].price << "\t"
                    << lowStockBooks[i].quantity << "\t" << lowStockBooks[i].borrowCount << endl;
            }
        }
    }/*在函数内部，首先声明了一个名为 lowStockBooks 的 vector，用于存储库存不足的图书。
       然后，通过使用 for 循环遍历 books 列表中的每一本书。
       这里使用了 const auto& 来声明一个常量引用，以便在循环中访问每本书的属性。book 是一个表示图书的对象。
       在循环体内部，对每本书的库存进行检查，如果某种图书的数量小于等于 5，则将其添加到 lowStockBooks 中。
       接着，通过判断 lowStockBooks 是否为空，来输出相应的提示信息或者列出库存不足的图书列表及其详细信息。*/

       //清空图书信息
    void clearAllBooks()
    {
        books.clear();  // 使用 clear() 函数清空 books 容器中的所有元素
        cout << "所有图书信息已清空。" << endl;  // 输出清空图书信息的提示信息
    }/*在函数内部，使用 books.clear() 函数来清空 books 容器中的所有元素，即将图书列表清空。
       然后，使用 cout 输出相应的提示信息，告知用户所有图书信息已被清空。*/

       //图书管理系统菜单
    void displayMenu()
    {
        cout << "欢迎使用图书管理系统，请选择操作：" << endl;
        cout << "1. 添加图书" << endl;
        cout << "2. 删除图书" << endl;
        cout << "3. 修改图书信息" << endl;
        cout << "4. 按书名查询图书" << endl;
        cout << "5. 按作者查询图书" << endl;
        cout << "6. 浏览图书信息" << endl;
        cout << "7. 按价格排序" << endl;
        cout << "8. 储存图书信息到文件" << endl;
        cout << "9. 批量添加图书" << endl;
        cout << "10. 借阅图书" << endl;
        cout << "11. 归还图书" << endl;
        cout << "12. 查找借阅次数最多的图书" << endl;
        cout << "13. 统计图书总数" << endl;
        cout << "14. 统计库存不足的图书" << endl;
        cout << "15. 清空图书信息" << endl;
        cout << "0. 退出系统" << endl;
    }

    /*-------完成人：刘颖-------*/

    //检测账号信息
    bool checkUser(const string& username, const string& password)
    {
        // 遍历 users 容器中的每个用户
        for (const auto& user : users)
        {
            // 检查用户名和密码是否与当前用户匹配
            if (user.username == username && user.password == password)
            {
                return true;  // 如果找到匹配的用户，返回 true
            }
        }
        return false;  // 如果未找到匹配的用户，返回 false
    }/*在函数内部，通过使用范围基的 for 循环遍历 users 容器中的每个用户。每次迭代时，将当前用户存储在 user 变量中。
       然后，检查当前用户的用户名和密码是否与传入的参数 username 和 password 匹配。
       如果匹配，则表示找到了匹配的用户，函数返回 true。
       如果遍历完整个 users 容器后仍未找到匹配的用户，则函数返回 false。*/

       //注册新用户
    void registerUser()
    {
        string username, password;  // 声明用户名和密码变量
        cout << "请输入用户名和密码：" << endl;  // 输出提示信息，要求用户输入用户名和密码
        cin >> username >> password;  // 从标准输入流读取用户输入的用户名和密码

        users.emplace_back(username, password);  // 使用 emplace_back 在 users 容器末尾添加一个新用户，参数为用户名和密码
        cout << "注册成功！" << endl;  // 输出注册成功的提示信息
    }/*在函数内部，首先声明了两个字符串变量 username 和 password，用于存储用户输入的用户名和密码。
       然后，通过使用 cout 输出提示信息，要求用户输入用户名和密码。接着，使用 cin 从标准输入流读取用户输入的用户名和密码。
       随后，使用 emplace_back 在 users 容器的末尾添加一个新的用户，其中参数为用户输入的用户名和密码。
       最后，使用 cout 输出注册成功的提示信息。*/

       //根据用户选择调用相应函数
    void processUserInput()
    {
        int choice;  // 声明整型变量 choice，用于存储用户的选择

        while (true)  // 不断循环显示菜单并处理用户输入
        {
            displayMenu();  // 调用 displayMenu 函数，输出菜单选项列表
            cout << "请输入选项: ";
            cin >> choice;  // 从标准输入读取用户的选择

            switch (choice)  // 根据用户的选择进行相应的操作
            {
            case 1:
                this->addBook();  // 添加图书
                break;
            case 2:
                this->deleteBook();  // 删除图书
                break;
            case 3:
                this->modifyBook();  // 修改图书信息
                break;
            case 4:
                this->queryByTitle();  // 按书名查询图书信息
                break;
            case 5:
                this->queryByAuthor();  // 按作者查询图书信息
                break;
            case 6:
                this->browseBookInfo();  // 浏览图书信息
                break;
            case 7:
                this->sortByPrice();  // 按价格排序
                break;
            case 8:
                this->saveToFile();  // 保存图书信息到文件
                break;
            case 9:
                this->addMultipleBooks();  // 批量添加图书
                break;
            case 10:
                this->borrowBook();  // 借出图书
                break;
            case 11:
                this->returnBook();  // 归还图书
                break;
            case 12:
                this->findMostBorrowedBook();  // 查找借阅量最多的图书
                break;
            case 13:
                this->countTotalBooks();  // 统计图书总数
                break;
            case 14:
                this->countLowStockBooks();  // 统计低库存图书数量
                break;
            case 15:
                this->clearAllBooks();  // 清空所有图书信息
                break;
            case 0:
                cout << "谢谢使用图书管理系统，再见！" << endl;  // 输出结束语并换行
                return;  // 结束程序
            default:
                cout << "无效的选项，请重新选择。" << endl;  // 输出提示信息
                break;
            }
        }
    }/*在函数内部，首先声明一个整型变量 choice，用于存储用户的选择。
       然后，通过一个无限循环不断显示菜单选项列表，并从标准输入中读取用户的选择。
       根据用户的选择，使用 switch 语句执行相应的操作函数。
       如果用户选择退出程序，则输出结束语并结束程序；否则，继续循环等待用户下一次输入。*/
};

//账号管理系统菜单
int main()
{
    LibrarySystem library;  // 创建一个图书馆系统实例

    int option;  // 声明整型变量 option，用于存储用户的选择

    while (true)  // 不断循环显示菜单并处理用户输入
    {
        cout << "\n请选择操作：" << endl;
        cout << "1. 登录" << endl;
        cout << "2. 注册" << endl;
        cout << "3. 退出" << endl;
        cout << "请输入数字选择操作: ";
        cin >> option;  // 从标准输入读取用户的选择

        switch (option)  // 根据用户的选择进行相应的操作
        {
        case 1:
        {
            string username, password;  // 声明字符串变量 username 和 password，用于存储用户输入的用户名和密码
            cout << "请输入用户名和密码：" << endl;
            cin >> username >> password;  // 从标准输入读取用户输入的用户名和密码

            if (library.checkUser(username, password))  // 调用图书馆系统的 checkUser 函数验证用户名和密码是否正确
            {
                cout << "用户名和密码正确，欢迎使用本系统！" << endl;
                library.processUserInput();  // 用户验证成功后，调用图书馆系统的 processUserInput 函数处理用户输入
            }
            else
            {
                cout << "用户名或密码不正确，请重新输入！" << endl;
            }
            break;
        }
        case 2:
        {
            library.registerUser();  // 调用图书馆系统的 registerUser 函数进行用户注册
            break;
        }
        case 3:
        {
            cout << "再见！" << endl;  // 输出结束语并换行
            return 0;  // 结束程序
        }
        default:
        {
            cout << "无效的选择，请重新输入！" << endl;  // 输出提示信息
            break;
        }
        }
    }

    return 0;
}/*在函数内部，首先创建一个图书馆系统的实例 library。
   然后，通过一个无限循环不断显示操作菜单并等待用户的选择。根据用户的选择，使用 switch 语句执行相应的操作。
   如果用户选择登录（选项1），则要求用户输入用户名和密码，并通过调用 library.checkUser() 函数验证用户名和密码是否正确。
   如果验证成功，则输出欢迎信息并调用 library.processUserInput() 函数处理用户输入；否则，输出错误提示信息。
   如果用户选择注册（选项2），则调用 library.registerUser() 函数进行用户注册。
   如果用户选择退出（选项3），则输出结束语并结束程序。
   如果用户选择其他无效选择，输出提示信息。*/