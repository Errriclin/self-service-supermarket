#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <windows.h>
#include <conio.h>
#include <ctype.h>
#include <errno.h>
#define RESET_PASSWORD_CODE "iforget"

// ANSI颜色代码
#define RESET   "\033[0m"
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define NAVYBLUE "\033[38;2;0;0;128m"
#define MIDBLUE  "\033[38;2;0;0;205m"
#define DOUGEBLUE "\033[38;2;30;144;255m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define PINK_201 "\033[38;5;201m"
// 文本样式
#define BOLD      "\033[1m"
#define UNDERLINE "\033[4m"

//定义商品结构体
typedef struct Product
{
    int id;
    char name[50];
    char category[50];
    float price;
    int stock;
    float discount;
    char listingDate[11];
    int shelfLife;
    struct Product *next;
}Product;

//定义购物车结构体
typedef struct Cart
{
    Product *product;
    int quantity;
    struct Cart *next;
}Cart;

//定义用户结构体
typedef struct User
{
    char username[100];
    char password[20];
    char tel[20];
    int userType;//0为管理员，1为会员
    int memberlevel;//会员等级分 0，1两级
    float originalprice;
    float discount;
    float totalspent;
    char registerdate[20];
    int isinitpwd;
    int received_gifts[100];
    int gift_count;
    struct User *next;
    Cart *cart;
}User;

//定义商品销售记录结构体
typedef struct Sales_record
{
    char date[30];
    int productid;
    char productname[50];
    int quantity;
    float total_income;
    struct Sales_record *next;
}Sales_record;

//定义礼物结构体
typedef struct Gift
{
    int gift_id;
    char name[50];
    int stock;
    float min_spend;
    int member_level;
    char start_date[11];
    char end_date[11];
    struct Gift *next;
}Gift;

User *userlist=NULL;
Product *productlist=NULL;
Sales_record *saleslist=NULL;

//清理缓冲区
void clearInputBuffer()
{
    while(getchar()!='\n');
}

//清屏
void clearscreen()
{
        system("cls");
}

//设置系统颜色
/*void setSystemcolor()
{
    system("COLOR F0");
}*/

//输入密码，回显功能，显示*号
void get_password(char *buffer,int max_length)
{
    int i=0;
    char ch;

    while(1)
    {
        ch=_getch();
        if(ch=='\r')
        {
            break;
        }
        else if(ch=='\b')
        {
            if(i>0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if(i<max_length-1)
        {
            buffer[i++]=ch;
            printf("*");
        }
    }
    buffer[i]='\0';
    printf("\n");
}

//主菜单
void display_welcomemenu()
{
    clearscreen();
    /*printf("---------------------------------\n");
    printf("|*******************************|\n");
    printf("|*                             *|\n");
    printf("|*                             *|\n");
    printf("|*      无人超市管理系统       *|\n");
    printf("|*                             *|\n");
    printf("|*                             *|\n");
    printf("|*         版本:2.0            *|\n");
    printf("|*                             *|\n");
    printf("|*                             *|\n");
    printf("|*          计机2班            *|\n");
    printf("|*         林霄   08           *|\n");
    printf("|*                             *|\n");
    printf("|*                             *|\n");
    printf("|********************************\n");
    printf("---------------------------------\n");*/
    printf(BOLD"--------------------------------------------------------------------------\n\n" RESET);
    printf(BLUE "██╗    ██╗███████╗██╗      ██████╗ ██████╗ ███╗   ███╗███████╗ ██╗ ██╗ ██╗\n");
    printf(     "██║    ██║██╔════╝██║     ██╔════╝██╔═══██╗████╗ ████║██╔════╝ ██║ ██║ ██║\n");
    printf(     "██║ █╗ ██║█████╗  ██║     ██║     ██║   ██║██╔████╔██║█████╗   ██║ ██║ ██║\n");
    printf(     "██║███╗██║██╔══╝  ██║     ██║     ██║   ██║██║╚██╔╝██║██╔══╝   ╚═╝ ╚═╝ ╚═╝\n" );
    printf(     "╚███╔███╔╝███████╗███████╗╚██████╗╚██████╔╝██║ ╚═╝ ██║███████╗ ██╗ ██╗ ██╗\n");
    printf(     " ╚══╝╚══╝ ╚══════╝╚══════╝ ╚═════╝ ╚═════╝ ╚═╝     ╚═╝╚══════╝ ╚═╝ ╚═╝ ╚═╝\n" RESET);
    printf(BOLD"\n--------------------------------------------------------------------------\n");
    printf("\t无人超市管理系统\t版本:1.3\n");
    printf("\t计机2班\t\t\t林霄08\n");
    printf(BOLD"------------------------------------------------------------------------\n");
    printf(BOLD RED"重要提示：若提示“按下回车键以继续”但按下无反应，请多按几次！\n" RESET );
    printf("------------------------------------------------------------------------\n" RESET);
    printf(BOLD "=========== 功能菜单 =============\n");
    printf("         1.【用户登录】\n");
    printf("         2.【新用户注册】\n");
    printf("         3.【管理员登录】\n");
    printf("         4.【退出系统】\n");
    printf("         5.【关于】\n");
    printf("======= 输入数字选项以继续 =======" RESET "\n");

}

//通过名字查找用户
User *findUserByName(const char *username)
{
    FILE *file=fopen("User.txt","r");
    if(!file)
    {
        printf(BOLD RED "文件打开失败，请稍后重试！\n" RESET );
        return NULL;
    }

    char line[300];
    while(fgets(line,sizeof(line),file))
    {
        User *foundUser=new User;

        if(!foundUser)
        {
            printf(BOLD RED "内存已满，无法创建会员！\n" RESET);
            fclose(file);
            return NULL;
        }

        if(sscanf(line,"%49[^,],%49[^,],%19[^,],%d,%d,%f,%d",
           foundUser->username,foundUser->password,foundUser->tel,
           &foundUser->userType,&foundUser->memberlevel,
           &foundUser->totalspent,&foundUser->isinitpwd)!=7)
        {
            printf(BOLD RED "错误：用户文件格式不正确...(findUserByName)！\n" RESET);
            delete foundUser;
            continue;
        }
        if(strcmp(foundUser->username,username)==0)
        {
            fclose(file);
            return foundUser;
        }
        delete foundUser;
    }
    fclose(file);
    return NULL;
}

//通过手机号修改密码
int resetPasswordFlow(User *user)
{
    char inputTel[20],newPwd[20];
    int retry=0;
    do
    {
        printf("请输入注册手机号（输入quit取消）：\n");
        scanf("%19s",inputTel);
        if(strcmp(inputTel,"quit")==0) return 0;

        if(strcmp(user->tel,inputTel)==0)
        {
            printf("验证通过，请输入新密码：\n");
            get_password(newPwd,sizeof(newPwd));

            FILE *origFile=fopen("User.txt","r");
            FILE *tempFile=fopen("TempUser.txt","w");
            if (!origFile||!tempFile)
            {
                printf(BOLD RED "错误：无法打开用户文件！\n" RESET);
                if (origFile) fclose(origFile);
                if (tempFile) fclose(tempFile);
                return 0;
            }

        char line[300];
        int found=0;
        while (fgets(line,sizeof(line),origFile))
        {
            User tmp;
            if (sscanf(line,"%49[^,],%49[^,],%19[^,],%d,%d,%f,%d",
                           tmp.username,tmp.password,tmp.tel,
                           &tmp.userType,&tmp.memberlevel,
                           &tmp.totalspent,&tmp.isinitpwd)==7)
            {
                if (strcmp(tmp.username,user->username)==0)
                {
                    fprintf(tempFile,"%s,%s,%s,%d,%d,%.2f,%d\n",
                        user->username,newPwd,user->tel,
                        user->userType,user->memberlevel,
                        user->totalspent,user->isinitpwd);
                    found=1;
                }
                else
                {
                    fputs(line,tempFile);
                }
            }
            else
            {
                fputs(line,tempFile);
            }
        }

        fclose(origFile);
        fclose(tempFile);

        if (found)
        {
            remove("User.txt");
            rename("TempUser.txt","User.txt");
            printf(BOLD GREEN "密码重置成功！\n" RESET);
        }
        else
        {
            remove("TempUser.txt");
            printf(BOLD RED "错误：用户数据未找到！\n" RESET);
        }

        printf("按回车键继续...\n");
        clearInputBuffer();
        getchar();
        return 1;
        }
         else
         {
            printf(BOLD RED "手机号不匹配！\n" RESET);
            if (++retry>=3)
            {
                printf(BOLD RED "错误次数过多，返回主菜单\n" RESET);
                clearInputBuffer();
                return 0;
            }
            printf("剩余尝试次数：%d\n",3-retry);
        }
    }
    while (1);
}

//用户登录--设置密码回显*
User *userlogin()
{
    printf(BOLD "========== 用户登录 ==========\n" RESET);
    char username[50];
    char password[50];

    while(1)
    {
        printf("请输入您的用户名（输入quit退出）：\n");
        scanf("%49s",username);
        if(strcmp(username,"quit")==0) return NULL;

        User *user=findUserByName(username);
        if(!user)
        {
            printf(BOLD RED"用户名不存在！\n" RESET);
            continue;
        }

        int attempt=0;
        while(attempt<5)
        {
            printf("请输入密码（输入%s重置密码）：\n",RESET_PASSWORD_CODE);
            get_password(password,sizeof(password));

            if(strcmp(password,RESET_PASSWORD_CODE)==0)
            {
                printf(BOLD "\n====== 密码重置流程 ======\n" RESET);
                if(resetPasswordFlow(user))
                {
                    printf(BOLD GREEN "密码重置成功，请重新登录！\n" RESET);
                    delete user;
                    while (getchar()!='\n');
                    getchar();
                    clearscreen();
                    return NULL;
                }
                break;
            }

            if(strcmp(user->password,password)==0)
            {
                printf(BOLD GREEN "登录成功，祝您购物愉快！\n" RESET);
                printf("按回车键继续...\n");
                while (getchar()!='\n');
                getchar();
                clearscreen();
                return user;
            }
            else
            {
                attempt++;
                printf(BOLD RED "密码错误，您还有 %d 次尝试机会\n" RESET ,5-attempt);
            }
        }

        if(attempt>=5)
        {
            printf(BOLD RED "连续错误次数过多，返回主菜单\n" RESET);
            delete user;
            printf("按回车键继续...\n");
            while(getchar()!='\n');
            getchar();
            return NULL;
        }
    }
}

//显示销售记录
void displaySalesToday()
{
    FILE *file=fopen("Sales.txt","r");
    if (!file)
    {
        printf(BOLD RED "错误，无法打开销售记录文件，请重试...(displaySalesToday)\n" RESET);
        return;
    }

    printf(BOLD "============================== 销售记录 ==============================\n" RESET );
    printf("%-16s%-8s%-16s%-16s%-8s%-8s%-16s\n","日期", "商品id", "商品名称", "商品种类", "数量", "收入", "会员名称");

    char line[300];
    while (fgets(line,sizeof(line),file))
    {
        int id,quantity;
        char date[50],productname[50],category[50],member[50];
        float income;

        if (sscanf(line,"%[^,],%d,%[^,],%[^,],%d,%f,%[^,\n]",date,&id,productname,category,&quantity,&income,member)!=7)
        {
            printf(BOLD RED "错误，销售记录文件格式不正确！\n" RESET);
            continue;
        }

        printf("%-16s%-8d%-16s%-16s%-8d%-8.2f%-16s\n",date,id,productname,category,quantity,income,member);
    }
    fclose(file);
}

//管理员登录
User *adminlogin()
{
    printf(BOLD "========== 管理员登录 ==========\n" RESET);
    char username[50];
    char password[50];
    printf("请输入您的用户名：\n");
    scanf("%49s",username);
    /*printf("请输入您的密码：\n");
    scanf("%49s",password);*/

    User *user=findUserByName(username);
    if(!user)
    {
        printf("用户名不存在！\n");
        printf("按回车键继续...\n");
        while (getchar()!='\n');
        getchar();
        return NULL;
    }
    int cnt=1;
    while (cnt<=5)
    {
        printf("请输入您的密码：\n");
        get_password(password,sizeof(password));

        if (strcmp(user->password,password)==0)
        {
            printf(BOLD GREEN"登录成功，祝您工作愉快！\n" RESET);
            printf("按回车键继续...\n");
            while (getchar()!='\n');
            getchar();
            clearscreen();
            return user;
        }
        else
        {
            printf(BOLD RED"密码错误，您还有 %d 次机会。\n" RESET ,5-cnt);
            cnt++;
        }
    }
    printf(BOLD RED "登录失败！\n" RESET);
    printf("按回车键继续...\n");
    while (getchar()!='\n');
    getchar();
    return NULL;
}

void adminPostMessage(User *admin)
{
    if(admin->userType!=0)
    {
        printf(BOLD RED "错误：非管理员无法使用此功能...(adminPostMessage)\n" RESET);
        return;
    }

    FILE *file=fopen("comment.txt","a");
    if(!file)
    {
        printf(BOLD RED "错误：无法打开评论文件...(adminPostMessage)\n" RESET);
        return;
    }

    time_t now=time(0);
    struct tm *timeinfo=localtime(&now);
    char dateStr[20];
    strftime(dateStr,sizeof(dateStr),"%Y-%m-%d",timeinfo);

    char message[301];
    printf(BOLD BLUE"\n========== 管理员留言 ==========\n" RESET);
    printf("请输入公告内容(300字以内)：\n");
    fgets(message,300,stdin);
    message[strcspn(message,"\n")]='\0';
    if(strlen(message)==0)
    {
        printf(BOLD RED "留言内容不能为空，请重新输入！\n" RESET);
        fclose(file);
        return;
    }
    fprintf(file,"[%s][ADMIN] %s: %s\n",dateStr,admin->username,message);
    fclose(file);
    printf(BLUE BOLD"\n管理员留言已发布！\n" RESET);
}

//管理员输入公告
void inBulletin(User *admin)
{
    if(admin->userType!=0)
    {
        printf(BOLD RED "错误：非管理员无法使用此功能...(adminPostMessage)\n" RESET);
        return;
    }

    FILE *file=fopen("bulletin.txt","a");
    if(!file)
    {
        printf(BOLD RED "错误：无法打开评论文件...(inBulletin)\n" RESET);
        return;
    }

    time_t now=time(0);
    struct tm *timeinfo=localtime(&now);
    char dateStr[20];
    strftime(dateStr,sizeof(dateStr),"%Y-%m-%d",timeinfo);

    char message[301];
    printf(BOLD BLUE"\n========== 管理员公告 ==========\n" RESET);
    printf("请输入公告内容(300字以内)：\n");
    fgets(message,300,stdin);
    message[strcspn(message,"\n")]='\0';
    if(strlen(message)==0)
    {
        printf(BOLD RED "公告内容不能为空，请重新输入！\n" RESET);
        fclose(file);
        return;
    }
    fprintf(file,"[%s][ADMIN] %s: %s\n",dateStr,admin->username,message);
    fclose(file);
    printf(BLUE BOLD"\n管理员公告已发布！\n" RESET);
}

//输出公告内容
void outbulletin()
{
    FILE *file=fopen("bulletin.txt","r");
    if(!file)
    {
        printf(BOLD RED"\n暂无任何公告\n" RESET);
        return;
    }

    printf(CYAN "\n\n==================== 管理员公告 ====================\n\n" RESET);
    char line[300];
    while(fgets(line,sizeof(line),file))
    {
        if(strstr(line,"[ADMIN]"))
        {
            printf(CYAN BOLD" %s\n" RESET,line);
        }
    }
    printf(CYAN "-------------------------------------------------------------\n\n" RESET);

    fclose(file);
}

//通过管理员修改密码
void adminResetUserPassword()
{
    printf(BOLD "========== 用户密码重置 ==========\n" RESET);
    char username[50];
    printf("请输入需要重置密码的用户名(输入quit退出)：\n");
    scanf("%49s",username);
    if (strcmp(username,"quit")==0) return;

    User *user=findUserByName(username);
    if (!user)
    {
        printf(BOLD RED "用户 %s 不存在！\n" RESET,username);
        return;
    }

    char newPwd[20],confirmPwd[20];
    printf("请输入新密码：\n");
    scanf("%19s",newPwd);
    printf("请确认新密码：\n");
    scanf("%19s",confirmPwd);
    if (strcmp(newPwd,confirmPwd)!=0)
    {
        printf(BOLD RED "两次输入的密码不一致！\n" RESET);
        delete user;
        return;
    }

    FILE *origFile=fopen("User.txt","r");
    FILE *tempFile=fopen("TempUser.txt","w");
    if (!origFile||!tempFile)
    {
        printf("错误：无法打开用户文件！\n");
        if (origFile) fclose(origFile);
        if (tempFile) fclose(tempFile);
        delete user;
        return;
    }

    char line[300];
    int found=0;
    while (fgets(line,sizeof(line),origFile))
    {
        User tmp;
        if (sscanf(line,"%49[^,],%49[^,],%19[^,],%d,%d,%f,%d",
                   tmp.username,tmp.password,tmp.tel,
                   &tmp.userType,&tmp.memberlevel,
                   &tmp.totalspent,&tmp.isinitpwd)==7)
        {
            if (strcmp(tmp.username,username)==0)
            {
                fprintf(tempFile,"%s,%s,%s,%d,%d,%.2f,%d\n",
                        tmp.username,newPwd,tmp.tel,
                        tmp.userType,tmp.memberlevel,
                        tmp.totalspent,tmp.isinitpwd);
                found=1;
            }
            else
            {
                fputs(line,tempFile);
            }
        }
        else
        {
            fputs(line,tempFile);
        }
    }

    fclose(origFile);
    fclose(tempFile);
    delete user;

    if (found)
    {
        remove("User.txt");
        rename("TempUser.txt","User.txt");
        printf(BOLD GREEN "用户 %s 的密码已重置！\n" RESET,username);
    }
    else
    {
        remove("TempUser.txt");
        printf(BOLD RED "错误：用户数据更新失败！\n" RESET);
    }
}

//注册会员
User *Register_User()
{
    printf(BOLD "========== 新用户注册 ==========\n" RESET);
    char username[50];
    printf("请输入用户名：\n");
    scanf("%49s",username);

    if (findUserByName(username)!=NULL)
    {
        printf(BOLD RED "用户名已被占用！\n" RESET);
        printf("按回车键继续...\n");
        while (getchar()!='\n');
        getchar();
        return NULL;
    }

    User *newUser=new User;
    if(!newUser)
    {
        printf(BOLD RED"内存分配失败!\n" RESET);
        return NULL;
    }
    strcpy(newUser->username,username);

    char password[20],tmp[20];
    printf("请输入密码：\n");
    scanf("%19s", password);
    printf("请再次确认密码：\n");
    scanf("%19s", tmp);

    if (strcmp(password,tmp)!=0)
    {
        printf(BOLD RED "两次密码输入不一致！\n" RESET );
        delete newUser;
        printf("按回车键继续...\n");
        while (getchar()!='\n');
        getchar();
        return NULL;
    }
    strcpy(newUser->password,password);

    printf("请输入手机号码：\n");
    scanf("%19s",newUser->tel);
    if (strlen(newUser->tel)!=11)
    {
        printf(BOLD RED "错误：手机号必须为11位！\n" RESET);
        delete newUser;
        printf("按回车键继续...\n");
        while (getchar()!='\n');
        getchar();
        return NULL;
    }

    newUser->userType=1;
    newUser->memberlevel=0;
    newUser->totalspent=0.0;
    newUser->isinitpwd=1;
    newUser->cart=NULL;
    newUser->next=NULL;

    newUser->gift_count=0;
    memset(newUser->received_gifts,0,sizeof(newUser->received_gifts));

    time_t now=time(0);
    struct tm *timeinfo=localtime(&now);
    strftime(newUser->registerdate,sizeof(newUser->registerdate),"%Y-%m-%d",timeinfo);

    FILE *file=fopen("User.txt","a");
    if (!file)
    {
        printf(BOLD RED "错误：无法保存用户信息！\n" RESET );
        delete newUser;
        return NULL;
    }

    fprintf(file,"%s,%s,%s,%d,%d,%.2f,%d,%s,%d",
            newUser->username,
            newUser->password,
            newUser->tel,
            newUser->userType,
            newUser->memberlevel,
            newUser->totalspent,
            newUser->isinitpwd,
            newUser->registerdate,
            newUser->gift_count);

    for (int i=0;i<newUser->gift_count;i++)
    {
        fprintf(file, ",%d", newUser->received_gifts[i]);
    }
    fprintf(file,"\n");
    fclose(file);

    printf(BOLD GREEN "注册成功！欢迎 %s\n" RESET ,newUser->username);
    printf("按回车键继续...\n");
    while (getchar()!='\n');
    getchar();
    clearscreen();
    return newUser;
}


//用链表加载商品
void loadProduct()
{
    FILE *file=fopen("Product.txt","r");
    if (!file)
    {
        printf(BOLD RED "错误，无法打开商品文件，请重试...(loadProduct)\n" RESET);
        return;
    }

    char line[300];
    Product *tail=NULL;

    while (fgets(line,sizeof(line),file))
    {
        Product *newProduct=new Product;
        if (sscanf(line,"%d,%[^,],%[^,],%f,%d,%f,%10[^,],%d",
                   &newProduct->id,newProduct->name,
                   newProduct->category,&newProduct->price,
                   &newProduct->stock,&newProduct->discount,
                   newProduct->listingDate,&newProduct->shelfLife)!=8)
        {
            newProduct->discount=1.0;
        }

        newProduct->next=NULL;

        if (productlist==NULL)
        {
            productlist=newProduct;
        }
        else
        {
            tail->next=newProduct;
        }
        tail=newProduct;
    }
    fclose(file);
}

//保存商品信息
void saveProduct(int productId,int newstock)
{
    FILE *origFile=fopen("Product.txt","r");
    FILE *tempFile=fopen("TempProduct.txt","w");
    if (!origFile||!tempFile)
    {
        printf(BOLD RED "错误，无法打开商品文件...(saveProduct)\n" RESET);
        return;
    }

    char line[300];
    int found=0;
    while (fgets(line,sizeof(line),origFile))
    {
        Product p;
        if (sscanf(line,"%d,%49[^,],%49[^,],%f,%d,%f,%10[^,],%d",
                   &p.id,p.name,p.category,&p.price,&p.stock,
                   &p.discount,p.listingDate,&p.shelfLife)==8)
        {
            if (p.id==productId)
            {
                fprintf(tempFile,"%d,%s,%s,%.2f,%d,%.2f,%s,%d\n",
                        p.id,p.name,p.category,p.price,newstock,
                        p.discount,p.listingDate,p.shelfLife);
                found=1;
            }
            else
             {
                fputs(line,tempFile);
             }
        }
        else
        {
            fputs(line,tempFile);
        }
    }

    fclose(origFile);
    fclose(tempFile);

    if (found)
    {
        remove("Product.txt");
        rename("TempProduct.txt","Product.txt");
    }
     else
    {
        remove("TempProduct.txt");
        printf(BOLD RED "未找到商品ID %d\n" RESET ,productId);
    }
}

//加入购物车——链表
void addToCart(User* user,const char* productName,int quantity)
{
    FILE* file=fopen("Product.txt","r");
    if (!file)
    {
        printf(BOLD RED "错误：无法打开商品文件！\n" RESET );
        return;
    }

    char line[300];
    while (fgets(line,sizeof(line),file))
    {
        int id,stock;
        char name[50],category[50];
        float price,discount;

        if (sscanf(line, "%d,%[^,],%[^,],%f,%d,%f",&id,name,category,&price,&stock,&discount)!=6)
        {
            printf(BOLD RED "错误：商品文件格式不正确！\n" RESET );
            continue;
        }

        if (strcmp(name,productName)==0)
        {
            if (stock<quantity)
            {
                printf(BOLD RED "错误：库存不足！\n" RESET);
                fclose(file);
                return;
            }

            Product* product=new Product;
            product->id=id;
            strcpy(product->name,name);
            strcpy(product->category,category);
            product->price=price;
            product->stock=stock;
            product->discount=discount;

            Cart* current=user->cart;
            while (current!=NULL)
            {
                if (strcmp(current->product->name,productName)==0)
                {
                    current->quantity+=quantity;
                    printf("成功更新购物车：%s x%d\n",productName,quantity);
                    fclose(file);
                    return;
                }
                current=current->next;
            }

            Cart* newItem=new Cart();
            newItem->product=product;
            newItem->quantity=quantity;
            newItem->next=user->cart;
            user->cart=newItem;

            printf("成功添加到购物车：%s x%d\n",productName,quantity);
            fclose(file);
            return;
        }
    }

    fclose(file);
    printf(BOLD RED "错误：商品不存在！\n" RESET);
}

//查看购物车——链表
void viewCart(User *user)
{
    if (user->cart==NULL)
    {
        printf("购物车为空！\n");
        return;
    }

    char choice;
    do
    {
        float fruit_total=0.0;
        Cart *current=user->cart;
        while(current)
        {
            if(strcmp(current->product->category,"fruit")==0)
            {
                fruit_total+=current->product->price*current->quantity*current->product->discount;
            }
            current=current->next;
        }
        float fruit_combo_discount=1.0;
        if(fruit_total>88&&fruit_total<=188)
        {
            fruit_combo_discount=0.95;
        }
        else if(fruit_total>188&&fruit_total<300)
        {
            fruit_combo_discount=0.9;
        }
        else if(fruit_total>=300)
        {
            fruit_combo_discount=0.88;
        }

        printf(BOLD "============================== 购物车 ==============================\n" RESET);
        printf("%-8s%-16s%-16s%-16s%-8s%-8s%-16s\n","ID","名称","种类","价格","数量","折扣","总价");

        float total=0.0;
        float item_total=0.0;
        current=user->cart;
        while(current)
        {
            Product *p=current->product;
            item_total=p->price*current->quantity;

            item_total*=p->discount;
            if(strcmp(p->category,"fruit")==0)
            {
                item_total*=fruit_combo_discount;
            }

            printf("%-8d%-16s%-16s%-16.2f%-8d%-8.2f%-16.2f\n",
                   p->id,p->name,p->category,p->price,
                   current->quantity,p->discount,item_total);

            total+=item_total;
            current=current->next;
        }

        printf(BOLD "------------------------------------------------------------\n" RESET);
        if(fruit_combo_discount<1.0)
        {
            printf(BOLD GREEN "水果组合优惠：享 %.1f折！\n" RESET,fruit_combo_discount*10);
        }
        else
        {
            printf("再选购 %.2f元的水果可享受水果组合折扣哦，快去看看吧！\n",88-fruit_total);
        }

        float member_discount=1.0;
        if(user->memberlevel==0) member_discount=1.0;
        else if(user->memberlevel==1) member_discount=0.88;
        else if(user->memberlevel==2) member_discount=0.77;
        else if(user->memberlevel==3) member_discount=0.69;

        float final=total*member_discount;
        printf("小计：%.2f元\n",total);
        printf("您的会员等级为：%d\n",user->memberlevel);
        if(user->memberlevel>0)
        {
            printf("您可享受 %.1f 折会员折扣！\n",member_discount*10);
        }
        else
        {
            printf("暂时没有会员折扣哦！\n");
        }
        printf(BOLD BLUE "总计：%.2f元\n" RESET,final);

        printf(BOLD "============================================================\n" RESET);
        printf("1. 删除商品\n");
        printf("2. 返回\n");
        printf("请选择操作：\n");
        scanf(" %c",&choice);

        switch (choice)
        {
            case '1':
            {
                char productName[100];
                int quantity;
                printf("请输入要删除的商品名称：\n");
                scanf("%99s", productName);
                printf("请输入要删除的数量：\n");
                scanf("%d",&quantity);

                Cart *prev=NULL;
                Cart *current=user->cart;
                while(current!=NULL)
                {
                    if(strcmp(current->product->name,productName)==0)
                    {
                        if(current->quantity>quantity)
                        {
                            current->quantity-=quantity;
                            printf("成功删除 %s x%d\n",productName,quantity);
                        }
                        else
                        {
                            if(prev==NULL)
                            {
                                user->cart=current->next;
                            }
                            else
                            {
                                prev->next=current->next;
                            }
                            printf("成功删除 %s x%d\n",productName,current->quantity);
                            delete current;
                        }
                        break;
                    }
                    prev=current;
                    current=current->next;
                }
                if (current==NULL)
                {
                    printf(BOLD RED "未找到商品 %s\n" RESET,productName);
                }
                break;
            }
            case '2':
                return;
            default:
                printf("无效选项！\n");
        }
    } while (1);
}

//保存当天销售记录
void saveSalesRecord(int productId, const char *productName,const char*category, int quantity,float total,char username[])
{
    time_t now=time(0);
    struct tm* timeinfo=localtime(&now);

    char datestr[30];
    strftime(datestr,sizeof(datestr),"%Y-%m-%d",timeinfo);

    FILE *file=fopen("Sales.txt","a");
    if(!file)
    {
        printf(BOLD RED "无法打开销售文件！(saveSalesRecord)\n" RESET);
        return;
    }
    fprintf(file,"%s,%d,%s,%s,%d,%.2f,%s\n",datestr,productId,productName,category,quantity,total,username);
    fclose(file);
}

int isDateInRange(const char *start,const char *end)
{
    time_t now=time(NULL);
    struct tm tm_now=*localtime(&now);
    char current[11];
    strftime(current,sizeof(current),"%Y-%m-%d",&tm_now);
    return (strcmp(current,start)>=0&&strcmp(current,end)<=0);
}

void reduceGiftStock(int gift_id)
{
    Gift gifts[1000];
    int count=0;

    FILE *orig=fopen("Gift.txt","r");
    if (!orig)
    {
        fprintf(stderr,"无法打开文件: %s\n",strerror(errno));
        return;
    }

    char line[300];
    while (fgets(line,sizeof(line),orig)&&count<1000)
    {
        Gift *g=&gifts[count];
        if (sscanf(line,"%d,%49[^,],%d,%f,%d,%10[^,],%10s",
                  &g->gift_id,g->name,&g->stock,&g->min_spend,
                  &g->member_level,g->start_date,g->end_date)==7)
        {
            count++;
        }
    }
    fclose(orig);

    int updated=0;

    for (int i=0;i<count;i++)
     {
        if (gifts[i].gift_id==gift_id&&gifts[i].stock>0)
        {
            gifts[i].stock--;
            updated=1;
            break;
        }
    }

    if (!updated)
    {
        printf("未找到可更新的礼物\n");
        return;
    }

    FILE *out=fopen("Gift.txt","w");
    if (!out)
    {
        fprintf(stderr,"无法写入文件: %s\n",strerror(errno));
        return;
    }

    for (int i=0; i<count;i++)
     {
        Gift *g=&gifts[i];
        fprintf(out,"%d,%s,%d,%.2f,%d,%s,%s\n",
                g->gift_id,g->name,g->stock,g->min_spend,
                g->member_level,g->start_date,g->end_date);
    }
    fclose(out);
}

//查看是否可以领取礼物
void checkGiftEligibility(User *user,float currentPurchaseAmount)
{
    FILE *file=fopen("Gift.txt","r");
    if (!file)
    {
        printf(BOLD "暂无礼物活动！\n" RESET);
        return;
    }
    char line[300];
    int found=0;
    printf(BOLD GREEN "\n========== 可领取礼物 ==========\n" RESET);

    while (fgets(line,sizeof(line),file))
     {
        Gift g;
        if (sscanf(line, "%d,%49[^,],%d,%f,%d,%10[^,],%10s",
                   &g.gift_id,g.name,&g.stock,&g.min_spend,
                   &g.member_level,g.start_date,g.end_date)!=7)
        {
            continue;
        }


        if (currentPurchaseAmount>=g.min_spend&&
            user->memberlevel>=g.member_level&&
            isDateInRange(g.start_date,g.end_date)&&g.stock>0)
            {
                for(int i=0;i<user->gift_count;i++)
                {
                    if (user->received_gifts[i]==g.gift_id)
                    {
                        break;
                    }
            }

            printf(BOLD "[ID:%d] %s (需%d级会员单次消费满%.2f元，剩余%d件)\n" RESET,
                   g.gift_id,g.name,g.member_level,g.min_spend,g.stock);
            printf(BOLD "是否领取？(Y/N): " RESET);
            char choice;
            scanf(" %c",&choice);
            clearInputBuffer();

            if (toupper(choice)=='Y')
            {
                user->received_gifts[user->gift_count++]=g.gift_id;
                reduceGiftStock(g.gift_id);
                printf(BOLD GREEN "成功领取 %s！\n" RESET,g.name);
                found=1;
            }
        }
    }
    fclose(file);
    if (!found) printf(BOLD "暂无符合要求的礼物。\n" RESET);

}

//查看本次购物已收到的礼物
void viewReceivedGifts(User *user)
{
    if(user->gift_count==0)
    {
        printf(BOLD "您尚未领取任何礼物。\n" RESET);
        return;
    }

    FILE *file=fopen("Gift.txt","r");
    if(!file)
    {
        printf(BOLD RED "错误：礼物数据不可用...(viewReceivedGifts)\n" RESET);
        return;
    }

    printf(BOLD "\n========== 已领取的礼物 ==========\n" RESET );
    char line[300];
    while (fgets(line,sizeof(line),file))
    {
        Gift g;
        if (sscanf(line,"%d,%[^,],%d,%f,%d,%10[^,],%10s",
                  &g.gift_id,g.name,&g.stock,&g.min_spend,
                  &g.member_level,g.start_date,g.end_date)!=7)
                  {
                    continue;
                  }

        for (int i=0;i<user->gift_count;i++)
        {
            if(user->received_gifts[i]==g.gift_id)
            {
                printf(BOLD "- %s (ID:%d)\n" RESET ,g.name,g.gift_id);
                break;
            }
        }
    }
    fclose(file);
}

//通过管理员添加礼物
void adminPrepareGift()
{
    Gift g;
    printf(BOLD "\n========== 新增礼物活动 ==========\n" RESET);
    printf("礼物ID：");
    scanf("%d",&g.gift_id);
    printf("礼物名称：");
    scanf("%49s",g.name);
    printf("礼物库存：");
    scanf("%d",&g.stock);
    printf("领取最低消费：");
    scanf("%f",&g.min_spend);
    printf("会员等级要求：");
    scanf("%d",&g.member_level);
    printf("开始时间(YYYY-MM-DD)：");
    scanf("%10s",g.start_date);
    printf("结束时间(YYYY-MM-DD)：");
    scanf("%10s",g.end_date);
    clearInputBuffer();

    FILE *file=fopen("Gift.txt","a");
    if(file)
    {
        fprintf(file,"%d,%s,%d,%.2f,%d,%s,%s\n",
                g.gift_id,g.name,g.stock,g.min_spend,
                g.member_level,g.start_date,g.end_date);
        fclose(file);
        printf(BOLD GREEN "礼物活动已发布！\n" RESET);
    }
    else
    {
        printf(BOLD RED "保存失败！\n" RESET);
    }
}

//结算时输出小票
void displayCartSummary(User *user)
{
    if(user->cart==NULL)
    {
        printf("购物车为空！\n");
        return;
    }
    float fruit_total=0.0;
    Cart *current=user->cart;
    while(current)
    {
        if (strcmp(current->product->category,"fruit")==0)
        {
            fruit_total+=current->product->price*current->quantity*current->product->discount;
        }
        current=current->next;
    }

    float fruit_combo_discount=1.0;
    if(fruit_total>88&&fruit_total<=188)
    {
        fruit_combo_discount=0.95;
    }
    else if(fruit_total>188&&fruit_total<300)
    {
        fruit_combo_discount=0.9;
    }
    else if(fruit_total>=300)
    {
        fruit_combo_discount=0.88;
    }

    printf(BOLD BLUE "==================================== 小票信息 ====================================\n" RESET);
    printf("%-8s%-16s%-16s%-16s%-8s%-8s%-16s\n","ID","名称","种类","价格","数量","折扣","总价");

    float total=0.0;
    current=user->cart;
    while(current)
    {
        Product *p=current->product;
        float item_total=p->price*current->quantity;
        item_total*=p->discount;
        if(strcmp(p->category,"fruit")==0)
        {
            item_total*=fruit_combo_discount;
        }

        printf("%-8d%-16s%-16s%-16.2f%-8d%-8.2f%-16.2f\n",
               p->id,p->name,p->category,p->price,
               current->quantity,p->discount,item_total);

        total+=item_total;
        current=current->next;
    }

    printf(BOLD BLUE "==================================================================================\n" RESET);
}


//结算——链表操作，保存在文件
void checkout(User *user)
{
    if(user->cart==NULL)
    {
        printf("您的购物车为空哦！请先选购吧！\n");
        return;
    }

    displayCartSummary(user);

    float fruit_total=0.0;
    Cart *current=user->cart;
    while(current)
    {
        if(current->product->stock<current->quantity)
        {
            printf(BOLD RED "您选择的 %s 库存不足哦，仅剩 %d 件\n" RESET ,current->product->name,current->product->stock);
            return;
        }
        if(strcmp(current->product->category,"fruit")==0)
        {
            fruit_total+=current->product->price*current->quantity*current->product->discount;
        }
        current=current->next;
    }

    float fruit_combo_discount=1.0;
    if(fruit_total>=88&&fruit_total<188)
    {
        fruit_combo_discount=0.95;
        printf(BOLD GREEN"\n水果组合优惠：满88元享95折！\n" RESET);
    }
    else if(fruit_total>=188&&fruit_total<300)
    {
        fruit_combo_discount=0.90;
        printf(BOLD GREEN"\n水果组合优惠：满188元享9折！\n" RESET);
    }
    else if(fruit_total>=300)
    {
        fruit_combo_discount=0.88;
        printf(BOLD GREEN"\n水果组合优惠：满300元享88折！\n" RESET);
    }

    float total=0.0;
    float item_total=0.0;
    current=user->cart;
    while(current)
    {
        float item_total=0.0;
        item_total+=(current->product->price)*(current->quantity);
        item_total*=current->product->discount;
        if(strcmp(current->product->category,"fruit")==0)
        {
            item_total*=fruit_combo_discount;
        }

        total+=item_total;
        current=current->next;
    }

    float member_discount=1.0;
    if(user->memberlevel==0) member_discount=1.0;
    else if(user->memberlevel==1) member_discount=0.88;
    else if(user->memberlevel==2) member_discount=0.77;
    else if(user->memberlevel==3) member_discount=0.69;
    float final=total*member_discount;
    printf(BOLD "--------------------------------------------------\n");//50
    printf("水果组合金额：%.2f元\n",fruit_total);
    if(fruit_combo_discount==1.0)
    {
        printf("暂无组合优惠!\n");
    }
    else
    {
        printf("水果组合优惠：%.1f折\n",fruit_combo_discount*10);
    }
    printf("小计：%.2f 元\n",total);
    printf("会员等级：%d\n",user->memberlevel);
    if(member_discount==1.0)
    {
        printf("暂无会员优惠!\n");
    }
    else
    {
        printf("会员优惠：%.1f折\n",member_discount*10);
    }
    printf("--------------------------------------------------\n");
    printf(BLUE "总计：%.2f 元\n" RESET,final);


    current=user->cart;
    while(current!=NULL)
    {
        int newStock=current->product->stock-current->quantity;
        saveProduct(current->product->id,newStock);

        float sales_total=current->product->price*current->product->discount;
        if(strcmp(current->product->category,"fruit")==0)
        {
            sales_total*=fruit_combo_discount;
        }
        sales_total*=current->quantity*member_discount;
        saveSalesRecord(current->product->id,current->product->name,
                        current->product->category,current->quantity,
                        sales_total,user->username);

        current=current->next;
    }

    while(user->cart)
    {
        Cart *head=user->cart;
        user->cart=user->cart->next;
        delete head;
    }

    user->totalspent+=final;
    if(user->totalspent>=200&&user->totalspent<2000) user->memberlevel=1;
    else if(user->totalspent>=2000&&user->totalspent<4000) user->memberlevel=2;
    else if(user->totalspent>=4000) user->memberlevel=3;

    FILE *origFile=fopen("User.txt", "r");
    FILE *tempFile=fopen("TempUser.txt", "w");
    if (!origFile||!tempFile)
    {
        printf(BOLD RED "错误：无法更新用户信息！\n" RESET);
        return;
    }

    char line[300];
    int found=0;
    while (fgets(line,sizeof(line),origFile))
    {
        User tmp;
        if (sscanf(line,"%99[^,],%19[^,],%19[^,],%d,%d,%f,%d,%19[^,],%d",
                  tmp.username,tmp.password,tmp.tel,
                  &tmp.userType,&tmp.memberlevel,
                  &tmp.totalspent,&tmp.isinitpwd,
                  tmp.registerdate,&tmp.gift_count)==9)
        {
            if (strcmp(tmp.username,user->username)==0)
            {
                tmp.memberlevel=user->memberlevel;
                tmp.totalspent=user->totalspent;
                found=1;
            }

            fprintf(tempFile,"%s,%s,%s,%d,%d,%.2f,%d,%s,%d\n",
                   tmp.username,tmp.password,tmp.tel,
                   tmp.userType,tmp.memberlevel,
                   tmp.totalspent,tmp.isinitpwd,tmp.registerdate,tmp.gift_count);
        }
        else
        {
            fputs(line,tempFile);
        }
    }

    fclose(origFile);
    fclose(tempFile);

    if (found)
    {
        remove("User.txt");
        rename("TempUser.txt","User.txt");
    }
    else
    {
        remove("TempUser.txt");
        printf(BOLD RED "错误：用户数据更新失败！\n" RESET);
    }

    printf(BOLD "结算成功！最终金额：%.2f!\n" RESET ,final);
    printf(BOLD "用户 %s 您已在我店共消费：%.2f 元，会员等级：%d！\n感谢您，欢迎下次光临！\n" RESET,
           user->username,user->totalspent,user->memberlevel);
    checkGiftEligibility(user,final);
}

//通过上架时间推荐水果
void recommendRecentFruit()
{
    FILE *file=fopen("Product.txt","r");
    if(!file)
    {
        printf(BOLD RED "错误，无法获取商品信息...(recommendRecentFruit)\n" RESET);
        return;
    }

    time_t now=time(NULL);
    struct tm *tm_now=localtime(&now);
    char current_date[11];
    strftime(current_date,sizeof(current_date),"%Y-%m-%d",tm_now);

    struct tm tm_yesterday=*tm_now;
    tm_yesterday.tm_mday-=1;
    mktime(&tm_yesterday);
    char yesterday_date[11];
    strftime(yesterday_date,sizeof(yesterday_date),"%Y-%m-%d",&tm_yesterday);

    printf("\n");
    printf(BOLD GREEN "========== 新鲜到货水果推荐 ==========\n" RESET);
    printf("%-8s%-16s%-16s%-16s\n","ID","名称","进货日期","库存");

    char line[300];
    int found=0;
    while(fgets(line,sizeof(line),file))
    {
        Product p;
        if(sscanf(line,"%d,%[^,],%[^,],%f,%d,%f,%10[^,],%d",
                  &p.id,p.name,p.category,&p.price,
                  &p.stock,&p.discount,p.listingDate,&p.shelfLife)!=8)
                  {
                      continue;
                  }
        if(strcmp(p.category,"fruit")!=0) continue;
        if(strcmp(p.listingDate,current_date)==0||
           strcmp(p.listingDate,yesterday_date)==0)
           {
               printf("%-8d%-16s%-16s%-16d\n",p.id,p.name,p.listingDate,p.stock);
               found=1;
           }
    }
    fclose(file);
    if(!found)
    {
        printf("暂时没有刚到的水果哦，看看其他商品吧！\n");
    }
    printf("\n");
}

//推荐折扣力度最大的五件商品
void recommendLowestDiscount()
{
    FILE *file=fopen("Product.txt","r");
    if(!file)
    {
        printf(BOLD RED"错误，无法获取商品信息...(recommendLowestDiscount)\n" RESET);
        return;
    }

    Product top[5]={0};
    int count=0;

    char line[300];
    while(fgets(line,sizeof(line),file))
    {
        Product p;
        if(sscanf(line,"%d,%[^,],%[^,],%f,%d,%f,%10[^,],%d",
                  &p.id,p.name,p.category,&p.price,
                  &p.stock,&p.discount,p.listingDate,&p.shelfLife)!=8)
        {
            continue;
        }

        int i,j;
        if(count<5&&p.discount<1.00)
        {
            top[count++]=p;
        }
        else
        {
            int maxIndex=0;
            for(i=1;i<5;i++)
            {
                if(top[i].discount>top[maxIndex].discount)
                {
                    maxIndex=1;
                }
            }
            if(p.discount<top[maxIndex].discount)
            {
                top[maxIndex]=p;
            }
        }
    }
    fclose(file);
    int i,j;
    Product tmp;
    for(i=0;i<count-1;i++)
    {
        for(j=0;j<count-1-i;j++)
        {
            if(top[j].discount>top[j+1].discount)
            {
                tmp=top[j];
                top[j]=top[j+1];
                top[j+1]=tmp;
            }
        }
    }

    if(count>0)
    {
        printf(BOLD YELLOW "======== 每日有折扣 ========" RESET);
        printf("\n");
        printf("%-8s%-16s%-16s%-16s%-8s\n","id","名称","类别","上市日期","折扣");
        for(i=0;i<count;i++)
        {
            printf("%-8d%-16s%-16s%-16s%-8.2f\n",
                   top[i].id,top[i].name,top[i].category,
                   top[i].listingDate,top[i].discount);
        }
        printf("\n");
    }

    else
    {
        printf("暂无折扣商品哦！看看别的吧！\n");
    }

}

// 比较函数，用于qsort排序
int compareProductID(const void *a,const void *b)
{
    Product *productA=(Product*)a;
    Product *productB=(Product*)b;
    return (productA->id-productB->id);
}

//显示商品列表函数
void displayProduct()
{
    FILE *file=fopen("Product.txt","r");
    if (!file)
    {
        printf(BOLD RED "错误：无法打开商品文件...(displayProduct)\n" RESET);
        return;
    }

    Product *products=NULL;
    int count=0;
    char line[300];
    while(fgets(line,sizeof(line),file))
    {
        Product p;
        if(sscanf(line,"%d,%[^,],%[^,],%f,%d,%f,%10[^,],%d",
                   &p.id,p.name,p.category,&p.price,&p.stock,
                   &p.discount,p.listingDate,&p.shelfLife)==8)
        {
            Product *temp=(Product*)realloc(products,(count + 1)*sizeof(Product));
            if (!temp)
            {
                printf(BOLD RED "内存分配失败\n" RESET);
                fclose(file);
                free(products);
                return;
            }
            products=temp;
            products[count++]=p;
        }
    }
    fclose(file);

    qsort(products,count,sizeof(Product),compareProductID);//时间复杂度O(nlogn)

    printf(BOLD "\n=========================================== 商品列表 ===========================================\n" RESET);
    printf("%-8s%-16s%-16s%-8s%-8s%-8s%-16s%-8s%-16s\n",
           "ID","名称","种类","售价","库存","折扣","上市日期","保质期","状态");

    for(int i=0;i<count;i++)
    {
        const Product *p=&products[i];
        const char *status;
        if(p->shelfLife<=0)
        {
            status="不过期";
        }
        else
        {
            time_t now=time(NULL);
            struct tm listing_tm;
            memset(&listing_tm,0,sizeof(listing_tm));
            sscanf(p->listingDate,"%d-%d-%d",
                   &listing_tm.tm_year,&listing_tm.tm_mon,&listing_tm.tm_mday);
            listing_tm.tm_year-=1900;
            listing_tm.tm_mon-=1;
            time_t expiration=mktime(&listing_tm)+p->shelfLife*86400;
            status=(now>expiration)?"已过期":"正常";
        }

        printf("%-8d%-16s%-16s%-8.2f%-8d%-8.2f%-16s%-8d%-16s\n",
               p->id,p->name,p->category,
               p->price,p->stock,p->discount,
               p->listingDate,p->shelfLife,
               status);
    }

    free(products);

    recommendRecentFruit();
    recommendLowestDiscount();
}

//过期商品自动清理
void expireProductCleanup()
{
    printf(BOLD"\n===== 过期商品清理 =====\n" RESET);

    FILE *file=fopen("Product.txt","r");
    if (!file)
    {
        printf(BOLD RED "错误：无法打开商品文件！\n" RESET );
        return;
    }

    FILE *tempFile=fopen("TempProduct.txt","w");
    if (!tempFile)
    {
        printf(BOLD RED "错误：无法创建临时文件！\n" RESET);
        fclose(file);
        return;
    }

    char line[300];
    int deleted=0;
    time_t now=time(NULL);

    while (fgets(line,sizeof(line),file))
     {
        Product p;
        if (sscanf(line,"%d,%[^,],%[^,],%f,%d,%f,%10[^,],%d",
                   &p.id,p.name,p.category,&p.price,&p.stock,&p.discount,p.listingDate,&p.shelfLife)==8)
        {
            if (p.shelfLife>0)
            {
                struct tm listing_tm;
                memset(&listing_tm,0,sizeof(listing_tm));
                sscanf(p.listingDate,"%d-%d-%d",
                       &listing_tm.tm_year,&listing_tm.tm_mon,&listing_tm.tm_mday);
                listing_tm.tm_year-=1900;
                listing_tm.tm_mon-=1;
                time_t expiration=mktime(&listing_tm)+p.shelfLife*86400;

                if (now>expiration)
                {
                    printf(BOLD RED "发现过期商品：%s (ID:%d)\n" RESET ,p.name,p.id);
                    deleted++;
                }

                else
                {
                    fputs(line,tempFile);
                }
            }

            else
            {
                fputs(line,tempFile);
            }
        }
    }

    fclose(file);
    fclose(tempFile);

    remove("Product.txt");
    rename("TempProduct.txt","Product.txt");

    printf(BOLD GREEN "清理完成！共移除 %d 个过期商品\n" RESET ,deleted);
    printf("按回车键继续...");
    clearInputBuffer();
    getchar();
}

//设置商品的售价与折扣
void setProductPrice()
{
    displayProduct();
    printf(BOLD YELLOW "=========== 设置商品折扣 ===========\n" RESET);

    int productId;
    float newDiscount,newPrice;
    printf("请输入要修改的商品ID(输入00000000返回): ");
    scanf("%d", &productId);
    if(productId==00000000) return;
    printf("请输入新的价格（务必两位小数！）：");
    scanf("%f",&newPrice);
    printf("请输入新的折扣率（0.0-1.0）（务必两位小数！）:");
    scanf("%f",&newDiscount);

    if(newDiscount<0||newDiscount>1)
    {
        printf(BOLD RED "错误：折扣率必须在0到1之间！\n" RESET);
        return;
    }

    FILE *originalFile=fopen("Product.txt","r");
    FILE *tempFile=fopen("TempProduct.txt","w");
    if(!originalFile||!tempFile)
    {
        printf(BOLD RED "错误：无法打开文件...(setProductPrice)！\n" RESET);
        return;
    }

    char line[300];
    int found=0;
    while(fgets(line,sizeof(line),originalFile))
    {
        int id,stock,shelflife;
        char name[50],category[50],listingdate[11];
        float price,discount;

        if(sscanf(line,"%d,%[^,],%[^,],%f,%d,%f,%[^,],%d",
               &id,name,category,&price,&stock,&discount,listingdate,&shelflife)!=8)
        {
            fprintf(tempFile,"%s",line);
            continue;
        }

        if(id==productId)
        {
            found=1;
            fprintf(tempFile,"%d,%s,%s,%.2f,%d,%.2f,%s,%d\n",
                    id,name,category,newPrice,stock,newDiscount,listingdate,shelflife);
        }
         else
        {
            fprintf(tempFile,"%s",line);
        }
    }

    fclose(originalFile);
    fclose(tempFile);

    if(found)
    {
        remove("Product.txt");
        rename("TempProduct.txt", "Product.txt");
        printf(BOLD GREEN "成功更新商品%d的价格为%.2f,折扣率为%.2f！\n" RESET ,productId,newPrice,newDiscount);
    }
    else
    {
        remove("TempProduct.txt");
        printf(BOLD RED "错误：未找到ID为%d的商品！\n" RESET ,productId);
    }
}

//补货与进货
void replenishStock()
{
    displayProduct();
    printf(BOLD BLUE "\n===== 商品补货/新品录入 =====\n" RESET);
    int productId,quantity,shelfLife;
    char name[50],category[50],listingDate[11];

    printf("请输入商品ID(输入00000000返回): ");
    scanf("%d",&productId);
    if(productId==00000000)
    {
        return;
    }
    clearInputBuffer();

    printf("请输入商品名称(输入return返回): ");
    scanf("%49s",name);
    if(strcmp(name,"return")==0)
    {
        return;
    }
    clearInputBuffer();

    printf("请输入商品种类: ");
    scanf("%49s",category);
    clearInputBuffer();

    printf("请输入销售价: ");
    float price;
    scanf("%f", &price);
    clearInputBuffer();

    printf("请输入上市日期(YYYY-MM-DD): ");
    scanf("%10s",listingDate);
    clearInputBuffer();

    printf("请输入保质期(天,若不过期请输入0): ");
    scanf("%d",&shelfLife);
    clearInputBuffer();

    printf("请输入进货数量: ");
    scanf("%d",&quantity);
    clearInputBuffer();

    FILE *file=fopen("Product.txt","a");
    fprintf(file,"%d,%s,%s,%.2f,%d,1.00,%s,%d\n",
            productId,name,category,price,quantity,listingDate,shelfLife);
    fclose(file);

    printf(BOLD GREEN "商品 %s 已成功录入！\n" RESET ,name);
}

//进货补货之后的成本记录，用于计算盈亏
void ReplenishCost()
{
    int productId,quantity;
    float costPrice;
    char productName[50];
    time_t now;
    struct tm*timeinfo;
    char timeStr[20];

    printf(BOLD "\n========== 进补货成本记录 ==========\n" RESET);
    printf("请输入商品ID(输入00000000返回)：");
    scanf("%d",&productId);
    if(productId==00000000) return;
    printf("请输入商品名称(输入return返回)：");
    scanf("%49s,",productName);
    if(strcmp(productName,"return")==0) return;
    printf("请输入进货单价：");
    scanf("%f",&costPrice);
    printf("请输入进货数量：");
    scanf("%d",&quantity);

    float totalCost=costPrice*quantity;

    time(&now);
    timeinfo=localtime(&now);
    strftime(timeStr,sizeof(timeStr),"%Y-%m-%d",timeinfo);

    FILE *file=fopen("Cost.txt","a");
    if(file)
    {
        fprintf(file,"%s,%d,%s,%.2f,%d,%.2f\n",timeStr,productId,productName,costPrice,quantity,totalCost);
        fclose(file);
        printf(BOLD GREEN "成本信息记录成功！\n" RESET );
    }
    else
    {
        printf(BOLD RED "错误，成本信息无法保存...(ReplenishCost)\n" RESET);
    }
}

//输出每日盈利
void displayDailyProfit()
{
    time_t now=time(NULL);
    struct tm *tm_now=localtime(&now);
    char currentDate[20];
    strftime(currentDate,sizeof(currentDate),"%Y-%m-%d",tm_now);

    float totalIncome=0;
    float totalCost=0;
    char line[300];

    FILE *salesfile=fopen("Sales.txt","r");
    if(salesfile)
    {
        while(fgets(line,sizeof(line),salesfile))
        {
            char date[20],productName[50],category[50],member[50];
            int productId,quantity;
            float income;
            if(sscanf(line,"%19[^,],%d,%49[^,],%49[^,],%d,%f,%49s",date,&productId,productName,category,&quantity,&income,member)==7)
            {
                if(strcmp(date,currentDate)==0)
                {
                    totalIncome+=income;
                }
            }
        }
        fclose(salesfile);
    }

    FILE *costfile=fopen("Cost.txt","r");
    if(costfile)
    {
        while(fgets(line,sizeof(line),costfile))
        {
            char dateTime[20];
            int productId,quantity;
            char productName[50];
            float price,cost;

            if(sscanf(line,"%19[^,],%d,%49[^,],%f,%d,%f",dateTime,&productId,productName,&price,&quantity,&cost)==6)
            {
                if(strcmp(dateTime,currentDate)==0)
                {
                    totalCost+=cost;
                }
            }
        }
        fclose(costfile);
    }

    float profit=totalIncome-totalCost;
    printf(BOLD "\n========== 当日盈利统计 ==========\n" RESET);
    printf("日期：%s\n",currentDate);
    printf("当天销售额：￥%.2f\n",totalIncome);
    printf("日期：%s\n",currentDate);
    printf("当天进货成本：￥%.2f\n",totalCost);
    printf(BOLD "------------------------------------\n");
    printf("当日盈利：￥%.2f\n\n" RESET ,profit);
}

//输出总盈亏状况
void displayTotalProfit()
{
    float totalIncome=0.0;
    float totalCost=0.0;
    char line[256];

    FILE *salesFile=fopen("Sales.txt","r");
    if(salesFile)
    {
        while(fgets(line,sizeof(line),salesFile))
        {
            char date[20],productName[50],category[50],member[50];
            int productId,quantity;
            float income;

            if(sscanf(line,"%19[^,],%d,%49[^,],%49[^,],%d,%f,%49s",
                   date,&productId,productName,category,&quantity,&income,member)==7)
                {
                    totalIncome+=income;
                }
        }
        fclose(salesFile);
    }
    else
    {
        printf(BOLD RED "错误：无法读取销售记录文件\n" RESET);
    }

    FILE *costFile=fopen("Cost.txt","r");
    if(costFile)
    {
        while(fgets(line,sizeof(line),costFile))
        {
            char datetime[20];
            int productId,quantity;
            char productName[50];
            float price,cost;

            if(sscanf(line,"%19[^,],%d,%49[^,],%f,%d,%f",
                   datetime,&productId,productName,&price,&quantity,&cost)==6)
                {
                    totalCost+=cost;
                }
        }
        fclose(costFile);
    }
    else
    {
        printf(BOLD RED "错误：无法读取成本记录文件\n" RESET);
    }

    float totalProfit=totalIncome-totalCost;
    printf(BOLD"\n========== 历史总盈亏统计 ==========\n" RESET);
    printf("累计销售额：￥%.2f\n",totalIncome);
    printf("累计进货成本：￥%.2f\n",totalCost);
    printf(BOLD "-----------------------------------\n");
    printf("总盈亏：￥%.2f\n\n" RESET ,totalProfit);

    printf("按回车键返回菜单...");
    getchar();
    getchar();
}

void writeComment(User *user)
{
    FILE *file=fopen("comment.txt","a");
    if(!file)
    {
        printf(BOLD RED "错误：无法打开评论文件...(writeComment)" RESET);
        return;
    }

    time_t now=time(0);
    struct tm *timeinfo=localtime(&now);
    char dateStr[20];
    strftime(dateStr,sizeof(dateStr),"%Y-%m-%d",timeinfo);

    char comment[301];
    printf(BOLD"\n========== 留下您的评论！==========\n" RESET);
    printf("请输入您的评论(最多300字)：\n");
    clearInputBuffer();
    fgets(comment,300,stdin);
    comment[strcspn(comment,"\n")]='\0';
    if(strlen(comment)==0)
    {
        printf(BOLD RED "评论内容不能为空，请重新输入！\n" RESET);
        fclose(file);
        return;
    }
    fprintf(file,"[%s] %s: %s\n",dateStr,user->username,comment);
    fclose(file);

    printf(BOLD GREEN "\n评论已成功提交，感谢您的反馈！\n" RESET);
}

void messages()
{
    FILE *file=fopen("comment.txt","r");
    if(!file)
    {
        printf(BOLD RED"\n暂无任何留言\n" RESET);
        return;
    }

    printf(CYAN "==================== 用户评论&管理员留言 ====================\n\n" RESET);
    char line[300];
    while(fgets(line,sizeof(line),file))
    {
        if(strstr(line,"[ADMIN]"))
        {
            printf(CYAN BOLD" %s\n" RESET,line);
        }
        else
        {
            printf(" %s\n",line);
        }
    }
    printf(CYAN "-------------------------------------------------------------\n\n" RESET);

    fclose(file);
}

//展示用户菜单
void userMenu(User *user)
{
    char choice;



    do
    {
        printf("\n");
        printf(BOLD YELLOW "██████╗ ██╗   ██╗██╗   ██╗██████╗ ██╗   ██╗██╗   ██╗██████╗ ██╗   ██╗██╗   ██╗    ██╗    ██╗    ██╗\n");
        printf(            "██╔══██╗██║   ██║╚██╗ ██╔╝██╔══██╗██║   ██║╚██╗ ██╔╝██╔══██╗██║   ██║╚██╗ ██╔╝    ██║    ██║    ██║\n");
        printf(            "██████╔╝██║   ██║ ╚████╔╝ ██████╔╝██║   ██║ ╚████╔╝ ██████╔╝██║   ██║ ╚████╔╝     ██║    ██║    ██║\n");
        printf(            "██╔══██╗██║   ██║  ╚██╔╝  ██╔══██╗██║   ██║  ╚██╔╝  ██╔══██╗██║   ██║  ╚██╔╝      ╚═╝    ╚═╝    ╚═╝\n");
        printf(            "██████╔╝╚██████╔╝   ██║   ██████╔╝╚██████╔╝   ██║   ██████╔╝╚██████╔╝   ██║       ██╗    ██╗    ██╗\n");
        printf(            "╚═════╝  ╚═════╝    ╚═╝   ╚═════╝  ╚═════╝    ╚═╝   ╚═════╝  ╚═════╝    ╚═╝       ╚═╝    ╚═╝    ╚═╝\n" RESET);
        outbulletin();
        printf(BOLD "=========== 会员菜单 ===========\n");//10+1+1+10
        printf("         1.【挑选商品】\n");
        printf("         2.【查看购物车】\n");
        printf("         3.【结算】\n");
        printf("         4.【我要评论】\n");
        printf("         5.【查看评论】\n");
        printf("         6.【我的礼物】\n");
        printf("         0.【退出】\n");
        printf("请选择操作：\n" RESET );
        scanf(" %c",&choice);

        switch(choice)
        {
            case '1':
            {
                displayProduct();
                int quantity;
                char productName[100];
                printf("请输入商品名称(输入return返回):\n");
                scanf("%99s",productName);
                if(strcmp(productName,"return")==0) break;
                printf("请输入您想要的数量：\n");
                scanf("%d",&quantity);
                addToCart(user,productName,quantity);
                break;
            }
            case '2':
                viewCart(user);
                break;
            case '3':
                checkout(user);
                break;
            case '4':
                writeComment(user);
                break;
            case '5':
                messages();
                break;
            case '6':
                viewReceivedGifts(user);
                break;
            case '0':
                clearscreen();
                printf(BOLD "系统数据已保存，感谢您的使用，祝您生活愉快！\n再见！\n");
                printf(BOLD"------------------------------------------------------------------------------------\n\n" RESET);
                printf(BOLD PINK_201"████████╗██╗  ██╗ █████╗ ███╗   ██╗██╗  ██╗    ██╗   ██╗ ██████╗ ██╗   ██╗ ██╗ ██╗ ██╗\n");
                printf(             "╚══██╔══╝██║  ██║██╔══██╗████╗  ██║██║ ██╔╝    ╚██╗ ██╔╝██╔═══██╗██║   ██║ ██║ ██║ ██║\n");
                printf(             "   ██║   ███████║███████║██╔██╗ ██║█████╔╝      ╚████╔╝ ██║   ██║██║   ██║ ██║ ██║ ██║\n");
                printf(             "   ██║   ██╔══██║██╔══██║██║╚██╗██║██╔═██╗       ╚██╔╝  ██║   ██║██║   ██║ ╚═╝ ╚═╝ ╚═╝\n");
                printf(             "   ██║   ██║  ██║██║  ██║██║ ╚████║██║  ██╗       ██║   ╚██████╔╝╚██████╔╝ ██╗ ██╗ ██╗\n");
                printf(             "   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝  ╚═╝       ╚═╝    ╚═════╝  ╚═════╝  ╚═╝ ╚═╝ ╚═╝\n" RESET);
                printf(BOLD"\n------------------------------------------------------------------------------------\n" RESET);
                printf("按回车以继续...\n" RESET);
                while(getchar()!='\n');
                getchar();
                return;
            default:
                printf(BOLD RED"无效选项！\n" RESET);
        }
        printf("按回车以继续...\n");
        while(getchar()!='\n');
        getchar();
        clearscreen();
    }while(1);
}

//管理员删除商品
void deleteProduct()
{
    displayProduct();
    printf(BOLD "\n===== 商品删除功能 =====\n" RESET);

    int productID;
    char productName[50];
    printf("请输入要删除的商品的id(输入00000000取消操作)：");
    scanf("%d",&productID);
    if(productID==00000000) return;

    printf("请输入要删除的商品的名称：");
    scanf("%49s",productName);

    FILE *file=fopen("Product.txt","r");
    if(!file)
    {
        printf(BOLD RED "错误，无法打开商品文件...(deleteProduct)\n");
        return;
    }

    int found=0;
    char line[300];
    while(fgets(line,sizeof(line),file))
    {
        Product p;
        if(sscanf(line,"%d,%[^,],%[^,],%f,%d,%f,%10[^,],%d",
                  &p.id,p.name,p.category,&p.price,&p.stock,
                  &p.discount,p.listingDate,&p.shelfLife)==8)
        {
            if(p.id==productID&&strcmp(p.name,productName)==0)
            {
                found=1;
                break;
            }
        }
    }
    fclose(file);
    if(!found)
    {
        printf(BOLD RED "错误，未找到匹配的商品！\n" RESET);
        return;
    }

    char confirm[10];
    printf(BOLD RED "确认要删除商品 %s (id：%d)吗？\n输入yes确认，no返回：" RESET,productName,productID);
    scanf("%9s",confirm);
    if(strcmp(confirm,"yes")!=0)
    {
        printf("取消删除操作！\n");
        return;
    }

    FILE *origFILE=fopen("Product.txt","r");
    FILE *tempFILE=fopen("TempProduct.txt","w");
    if(!origFILE||!tempFILE)
    {
        printf(BOLD RED "错误，无法打开文件...(deleteProduct)\n" RESET);
        return;
    }

    int deletep=0;
    while(fgets(line,sizeof(line),origFILE))
    {
        Product p;
        if(sscanf(line,"%d,%[^,],%[^,],%f,%d,%f,%10[^,],%d",
                  &p.id,p.name,p.category,&p.price,&p.stock,
                  &p.discount,p.listingDate,&p.shelfLife)==8)
        {
            if(p.id==productID&&strcmp(p.name,productName)==0)
            {
                deletep=1;
                continue;
            }
        }
        fputs(line,tempFILE);
    }
    fclose(origFILE);
    fclose(tempFILE);

    if(deletep)
    {
        remove("Product.txt");
        rename("TempProduct.txt", "Product.txt");
        printf(BOLD GREEN "成功删除商品 %s(id:%d)\n" RESET,productName,productID);
    }
    else
    {
        remove("TempProduct.txt");
        printf(BOLD GREEN "错误，删除操作失败...(deleteProduct)\n" RESET);
    }

}

//展示管理员菜单
void adminMenu(User *admin)
{
    char choice;
    do
    {
        printf("\n");
        printf(BOLD MAGENTA" █████╗ ██████╗ ███╗   ███╗██╗███╗   ██╗\n");
        printf(            "██╔══██╗██╔══██╗████╗ ████║██║████╗  ██║\n");
        printf(            "███████║██║  ██║██╔████╔██║██║██╔██╗ ██║\n");
        printf(            "██╔══██║██║  ██║██║╚██╔╝██║██║██║╚██╗██║\n");
        printf(            "██║  ██║██████╔╝██║ ╚═╝ ██║██║██║ ╚████║\n");
        printf(            "╚═╝  ╚═╝╚═════╝ ╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝\n" RESET);
        printf(BOLD "=========== 管理员菜单 ===========\n");//10+1+1+10
        printf("       1.【查看当天销售情况】\n");
        printf("       2.【设置商品价格与折扣】\n");
        printf("       3.【查看库存情况并补货或进货】\n");
        printf("       4.【修改密码】\n");
        printf("       5.【查询当天盈亏情况】\n");
        printf("       6.【查询历史总盈亏情况】\n");
        printf("       7.【自动清理过期商品】\n");
        printf("       8.【手动删除商品】\n");
        printf("       9.【查看商品列表】\n");
        printf("       c.【评论区留言】\n");
        printf("       m.【查看评论区】\n");
        printf("       b.【发布公告】\n");
        printf("       g.【配置礼物】\n");
        printf("       0.【退出】\n");
        printf("请选择操作：\n" RESET );
        if(scanf(" %c",&choice)!=1)
        {
            printf(BOLD RED "错误，请输入有效数字！\n" RESET);
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        switch(choice)
        {
            case '1':
                {
                    displaySalesToday();
                    break;
                }
            case '2':
                {
                    setProductPrice();
                    break;
                }
            case '3':
                {
                    replenishStock();
                    ReplenishCost();
                    break;
                }
            case '4':
                {
                    adminResetUserPassword();
                    break;
                }
            case '5':
                {
                    displayDailyProfit();
                    break;
                }
            case '6':
                {
                    displayTotalProfit();
                    break;
                }
            case '7':
                {
                    expireProductCleanup();
                    break;
                }
            case '8':
                {
                    deleteProduct();
                    break;
                }
            case '9':
                {
                    displayProduct();
                    break;
                }
            case 'c':
                {
                    adminPostMessage(admin);
                    break;
                }
            case 'm':
                {
                    messages();
                    break;
                }
            case 'b':
                {
                    inBulletin(admin);
                    break;
                }
            case 'g':
                {
                    adminPrepareGift();
                    break;
                }
            case '0':
                {
                    clearscreen();
                    printf(BOLD "系统数据已保存，感谢您的使用，祝您生活愉快！\n再见！\n");
                    printf("按回车以继续...\n" RESET );
                    while(getchar()!='\n');
                    getchar();
                    return;
                }
            default:
                printf(BOLD RED"无效选项！\n" RESET);
        }
        printf("按回车以继续...\n");
        while(getchar()!='\n');
        getchar();
        clearscreen();
    }while(1);
}

void About()
{
    printf(BOLD "==================== 关于 ====================\n" RESET);
    printf("\t无人超市管理系统\t1.3版本\n\n");
    printf("\t更新日志：\n1.修复了赠礼功能中礼物库存不会减少的问题\n");
    printf("2.修复了用户累计消费金额出现数据异常的问题\n");
    printf("3.修复了中文输入导致乱码的问题\n");
    printf("4.修复了结算时金额累加错误的问题\n");
    printf("5.新增了密码回显功能\n");
    printf("6.更新了商品列表的排序方式\n");
    printf("\t更新时间 2025年4月21日\n\n");
    printf("\t开发人员：林霄\n");
    printf(BOLD "==============================================\n\n" RESET);
}

int main()
{
    //setSystemcolor();
    char choice;
    do
    {
        display_welcomemenu();
        scanf(" %c",&choice);
        getchar();
        switch(choice)
        {
            case '1':
            {
                User *user=userlogin();
                if(user!=NULL)
                {
                    float discount;
                    printf(BOLD YELLOW"██╗  ██╗███████╗██╗     ██╗      ██████╗     ██╗    ██╗    ██╗\n");
                    printf(           "██║  ██║██╔════╝██║     ██║     ██╔═══██╗    ██║    ██║    ██║\n");
                    printf(           "███████║█████╗  ██║     ██║     ██║   ██║    ██║    ██║    ██║\n");
                    printf(           "██╔══██║██╔══╝  ██║     ██║     ██║   ██║    ╚═╝    ╚═╝    ╚═╝\n");
                    printf(           "██║  ██║███████╗███████╗███████╗╚██████╔╝    ██╗    ██╗    ██╗\n");
                    printf(           "╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝ ╚═════╝     ╚═╝    ╚═╝    ╚═╝\n" RESET);

                    if(user->memberlevel==0)
                    {
                        printf(BOLD "欢迎回来，%s！\n您的会员等级为：%d ，暂无可用折扣。\n",user->username,user->memberlevel,discount*100);
                    }
                    else if(user->memberlevel==1)
                    {
                        discount=0.88;
                        printf(BOLD "欢迎回来，%s！\n您的会员等级为：%d ，可享受%.1f折！\n",user->username,user->memberlevel,discount*10);
                    }
                    else if(user->memberlevel==2)
                    {
                        discount=0.77;
                        printf(BOLD "欢迎回来，%s！\n您的会员等级为：%d ，可享受%.1f折！\n",user->username,user->memberlevel,discount*10);
                    }
                    else if(user->memberlevel==3)
                    {
                        discount=0.69;
                        printf(BOLD "欢迎回来，%s！\n您的会员等级为：%d ，可享受%.1f折！\n",user->username,user->memberlevel,discount*10);
                    }
                    //outbulletin();
                    printf("按回车键继续...\n" RESET );
                    while (getchar()!='\n');
                    getchar();
                    clearscreen();
                    userMenu(user);
                    delete user;
                }
                break;
            }
            case '2':
            {
                User *newUser=Register_User();
                if(newUser!=NULL)
                {
                    delete newUser;
                }
                break;
            }
            case '3':
            {
                User *admin=adminlogin();
                if(admin!=NULL&&admin->userType==0)
                {
                    printf(BOLD "欢迎回来，管理员%s\n",admin->username);
                    printf("按回车键继续...\n" RESET );
                    while (getchar()!='\n');
                    getchar();
                    adminMenu(admin);
                    delete admin;
                }
                else
                {
                    printf( BOLD RED "登录失败，请检查您的管理员身份！\n" RESET );
                    printf(BOLD "按回车键继续...\n" RESET );
                    while (getchar()!= '\n');
                    getchar();
                    delete admin;
                }
                break;
            }
            case '4':
            {
                clearscreen();
                printf(BOLD "系统数据已保存，感谢您的使用，祝您生活愉快！\n再见！\n\n" RESET );
                printf(BOLD"-----------------------------------------------------------------------------\n\n" RESET);
                printf(BOLD PINK_201" ██████╗  ██████╗  ██████╗ ██████╗ ██████╗ ██╗   ██╗███████╗ ██╗ ██╗ ██╗\n");
                printf(             "██╔════╝ ██╔═══██╗██╔═══██╗██╔══██╗██╔══██╗╚██╗ ██╔╝██╔════╝ ██║ ██║ ██║\n");
                printf(             "██║  ███╗██║   ██║██║   ██║██║  ██║██████╔╝ ╚████╔╝ █████╗   ██║ ██║ ██║\n");
                printf(             "██║   ██║██║   ██║██║   ██║██║  ██║██╔══██╗  ╚██╔╝  ██╔══╝   ╚═╝ ╚═╝ ╚═╝\n");
                printf(             "╚██████╔╝╚██████╔╝╚██████╔╝██████╔╝██████╔╝   ██║   ███████╗ ██╗ ██╗ ██╗\n");
                printf(             " ╚═════╝  ╚═════╝  ╚═════╝ ╚═════╝ ╚═════╝    ╚═╝   ╚══════╝ ╚═╝ ╚═╝ ╚═╝\n" RESET);
                printf(BOLD"\n----------------------------------------------------------------------------\n" RESET);
                exit(0);
            }
            case '5':
            {

                About();
                printf("按回车键继续...\n" RESET );
                while (getchar()!='\n');
                getchar();
                clearscreen();
            }
            default:
                printf(BOLD RED "无效选项！\n" RESET);
        }
    }while(1);
}
