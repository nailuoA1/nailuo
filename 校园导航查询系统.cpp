#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 最大地点数量
#define MAX_SPOT 100
// 最大字符串长度
#define MAX_NAME 50
#define MAX_DESC 100
// 操作栈最大容量
#define MAX_STACK 100

// 地点结构体（线性表的元素）
typedef struct {
    char name[MAX_NAME];    // 地点名称
    char category[MAX_NAME];// 地点类别（教学楼/宿舍/食堂等）
    char desc[MAX_DESC];    // 地点描述
    float distance;         // 相对坐标（后续导航用，V1仅存储）
} Spot;

// 线性表结构
typedef struct {
    Spot data[MAX_SPOT];
    int length;             // 当前元素个数
} CampusList;

// ========== V2 新增：栈结构体 保存操作记录 ==========
typedef struct {
    int op_type;    // 1新增  2删除
    Spot spot;      // 保存被操作地点信息
    int index;      // 操作下标位置
} StackElem;

// 顺序栈
typedef struct {
    StackElem data[MAX_STACK];
    int top;
} OpStack;

CampusList list;
OpStack op_stack;

// ========== V2 栈基础函数 ==========
// 初始化栈
void init_stack()
{
    op_stack.top = -1;
}

// 入栈：保存操作记录
void push(int type, Spot s, int idx)
{
    if(op_stack.top >= MAX_STACK - 1)
    {
        printf("?? 操作记录栈已满\n");
        return;
    }
    op_stack.top++;
    op_stack.data[op_stack.top].op_type = type;
    op_stack.data[op_stack.top].spot = s;
    op_stack.data[op_stack.top].index = idx;
}

// 出栈：取出撤销记录
int pop(StackElem *e)
{
    if(op_stack.top == -1)
        return 0;
    *e = op_stack.data[op_stack.top];
    op_stack.top--;
    return 1;
}

// ========== 你V1原有全部函数 原封不动 ==========
// 1. 初始化校园地点表
void init_campus(CampusList *list) {
    list->length = 0;
    printf("? 校园地点表初始化完成\n");
}

// 2. 添加地点
int add_spot(CampusList *list, Spot spot) {
    if (list->length >= MAX_SPOT) {
        printf("? 地点表已满，无法添加\n");
        return 0;
    }
    list->data[list->length] = spot;
    // V2新增：新增操作入栈
    push(1, spot, list->length);
    list->length++;
    printf("? 成功添加地点：%s\n", spot.name);
    return 1;
}

// 3. 按名称删除地点
int delete_spot(CampusList *list, char *name) {
    int i, pos = -1;
    for (i = 0; i < list->length; i++) {
        if (strcmp(list->data[i].name, name) == 0) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        printf("? 未找到地点：%s\n", name);
        return 0;
    }
    // V2新增：删除前先把原数据入栈保存
    push(2, list->data[pos], pos);

    // 线性表删除：后续元素前移
    for (i = pos; i < list->length - 1; i++) {
        list->data[i] = list->data[i + 1];
    }
    list->length--;
    printf("? 成功删除地点：%s\n", name);
    return 1;
}

// 4. 按名称查询地点
int query_spot(CampusList *list, char *name) {
    int i;
    for (i = 0; i < list->length; i++) {
        if (strcmp(list->data[i].name, name) == 0) {
            printf("\n?? 地点信息：\n");
            printf("名称：%s\n", list->data[i].name);
            printf("类别：%s\n", list->data[i].category);
            printf("描述：%s\n", list->data[i].desc);
            return 1;
        }
    }
    printf("? 未找到地点：%s\n", name);
    return 0;
}

// 5. 打印所有地点
void print_all_spots(CampusList *list) {
    if (list->length == 0) {
        printf("??  地点表为空\n");
        return;
    }
    printf("\n?? 全部校园地点（共%d个）：\n", list->length);
    printf("%-20s %-10s %s\n", "名称", "类别", "描述");
    printf("----------------------------------------\n");
    for (int i = 0; i < list->length; i++) {
        printf("%-20s %-10s %s\n", 
               list->data[i].name, 
               list->data[i].category, 
               list->data[i].desc);
    }
}

// 6. 释放内存
void free_campus(CampusList *list) {
    list->length = 0;
    printf("? 校园地点表内存已释放\n");
}

// ========== V2 新增核心功能：撤销操作、查看历史日志 ==========
// 撤销上一步操作
void undo_operation()
{
    StackElem e;
    if(!pop(&e))
    {
        printf("?? 暂无可撤销的历史操作\n");
        return;
    }

    // 撤销新增：删掉最后一个
    if(e.op_type == 1)
    {
        list.length--;
        printf("? 撤销【新增地点】成功：%s\n", e.spot.name);
    }
    // 撤销删除：恢复原位置数据
    else if(e.op_type == 2)
    {
        for(int i = list.length; i > e.index; i--)
        {
            list.data[i] = list.data[i-1];
        }
        list.data[e.index] = e.spot;
        list.length++;
        printf("? 撤销【删除地点】成功：%s\n", e.spot.name);
    }
}

// 查看所有操作历史日志
void print_history()
{
    if(op_stack.top == -1)
    {
        printf("??  暂无任何操作记录\n");
        return;
    }
    printf("\n?? 操作历史日志记录：\n");
    for(int i = 0; i <= op_stack.top; i++)
    {
        if(op_stack.data[i].op_type == 1)
            printf("%d. 新增地点：%s\n", i+1, op_stack.data[i].spot.name);
        else
            printf("%d. 删除地点：%s\n", i+1, op_stack.data[i].spot.name);
    }
}

// 主菜单（V2新增2个选项）
void menu() {
    printf("\n===== 校园导航查询系统 V2.0（栈操作版）=====\n");
    printf("1. 添加地点\n");
    printf("2. 删除地点\n");
    printf("3. 查询地点\n");
    printf("4. 查看全部地点\n");
    printf("5. 撤销上一步操作\n");
    printf("6. 查看操作历史日志\n");
    printf("0. 退出系统\n");
    printf("请输入选择：");
}

int main() {
    init_campus(&list);
    init_stack();   // V2初始化栈

    // 初始化示例地点
    Spot s1 = {"第一教学楼", "教学楼", "公共课教学楼", 0.0};
    Spot s2 = {"学生宿舍A区", "宿舍", "本科生宿舍", 0.0};
    Spot s3 = {"第一食堂", "食堂", "校园主食堂", 0.0};
    add_spot(&list, s1);
    add_spot(&list, s2);
    add_spot(&list, s3);

    int choice;
    char name[MAX_NAME];
    Spot new_spot;

    while (1) {
        menu();
        scanf("%d", &choice);
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                printf("请输入地点名称：");
                fgets(new_spot.name, MAX_NAME, stdin);
                new_spot.name[strcspn(new_spot.name, "\n")] = 0;
                
                printf("请输入地点类别：");
                fgets(new_spot.category, MAX_NAME, stdin);
                new_spot.category[strcspn(new_spot.category, "\n")] = 0;
                
                printf("请输入地点描述：");
                fgets(new_spot.desc, MAX_DESC, stdin);
                new_spot.desc[strcspn(new_spot.desc, "\n")] = 0;
                
                new_spot.distance = 0.0;
                add_spot(&list, new_spot);
                break;
            
            case 2:
                printf("请输入要删除的地点名称：");
                fgets(name, MAX_NAME, stdin);
                name[strcspn(name, "\n")] = 0;
                delete_spot(&list, name);
                break;
            
            case 3:
                printf("请输入要查询的地点名称：");
                fgets(name, MAX_NAME, stdin);
                name[strcspn(name, "\n")] = 0;
                query_spot(&list, name);
                break;
            
            case 4:
                print_all_spots(&list);
                break;

            // V2新增功能入口
            case 5:
                undo_operation();
                break;
            case 6:
                print_history();
                break;
            
            case 0:
                free_campus(&list);
                printf("?? 退出系统\n");
                return 0;
            
            default:
                printf("? 无效输入，请重新选择\n");
        }
    }

    return 0;
}
