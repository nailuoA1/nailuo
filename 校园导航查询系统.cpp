#include <iostream>
 #include <cstdio>
 #include <cstring>
 #include <cstdlib>
 #include <clocale>
 using namespace std;
 #define MAX_SPOT 100
 #define MAX_NAME 50
 #define MAX_DESC 100
 #define MAX_STACK 100
 #define INF 99999
 #define MAX_CHILD 10
 #define MAX_QUE 120
 //地点结构体
 typedef struct {
     char name[MAX_NAME];
     char category[MAX_NAME];
     char desc[MAX_DESC];
     float distance;
 } Spot;
 //顺序线性表
 typedef struct {
     Spot data[MAX_SPOT];
     int length;
 } CampusList;
 //撤销栈元素
 typedef struct {
     int op_type;
     Spot spot;
     int index;
 } StackElem;
 typedef struct {
     StackElem data[MAX_STACK];
     int top;
 } OpStack;
 //V4多叉树
 typedef struct TreeNode {
     char cateName[MAX_NAME];
     int childCnt;
     struct TreeNode* child[MAX_CHILD];
     Spot spotList[MAX_SPOT];
     int spotNum;
 }TreeNode,*CategoryTree;
 //层序队列
 typedef struct{
     TreeNode* data[MAX_QUE];
     int front,rear;
 }TreeQue;
 //全局
 CampusList list;
 OpStack op_stack;
 int adjMatrix[MAX_SPOT][MAX_SPOT];
 int floydDist[MAX_SPOT][MAX_SPOT]; //V6 Floyd全局距离矩阵
 int floydPath[MAX_SPOT][MAX_SPOT]; //Floyd前驱路径矩阵
 char spotNameIndex[MAX_SPOT][MAX_NAME];
 CategoryTree root;
 //函数前置声明
 TreeNode* createTreeNode(const char* name);
 void build_category_tree();
 void initQue(TreeQue *q);
 int isQueEmpty(TreeQue *q);
 void enQue(TreeQue *q,TreeNode* n);
 TreeNode* deQue(TreeQue *q);
 void level_order_traverse();
 void search_by_category();
 void Dijkstra(int start, int dist[], int path[]);
 void show_shortest_path_dijkstra();
 void initFloyd();
 void Floyd();
 void show_floyd_path();
 void add_edge(); //V6新增：手动添加边
 //===================== V2 栈 撤销 =====================
 void init_stack()
 {
     op_stack.top = -1;
 }
 void push(int type, Spot s, int idx)
 {
     if(op_stack.top >= MAX_STACK - 1)
     {
         printf("操作记录栈已满\n");
         return;
     }
     op_stack.top++;
     op_stack.data[op_stack.top].op_type = type;
     op_stack.data[op_stack.top].spot = s;
     op_stack.data[op_stack.top].index = idx;
 }
 int pop(StackElem *e)
 {
     if(op_stack.top == -1)
         return 0;
     *e = op_stack.data[op_stack.top];
     op_stack.top--;
     return 1;
 }
 //===================== V1 线性表 =====================
 void init_campus(CampusList *list) {
     list->length = 0;
 }
 int add_spot(CampusList *list, Spot spot) {
     if (list->length >= MAX_SPOT) {
         printf("地点表已满，无法添加\n");
         return 0;
     }
     list->data[list->length] = spot;
     push(1, spot, list->length);
     strcpy(spotNameIndex[list->length], spot.name);
     list->length++;
     printf("成功添加地点：%s\n", spot.name);
     return 1;
 }
 int delete_spot(CampusList *list, char *name) {
     int i, pos = -1;
     for (i = 0; i < list->length; i++) {
         if (strcmp(list->data[i].name, name) == 0) {
             pos = i;
             break;
         }
     }
     if (pos == -1) {
         printf("未找到地点：%s\n", name);
         return 0;
     }
     push(2, list->data[pos], pos);
     for (i = pos; i < list->length - 1; i++) {
         list->data[i] = list->data[i + 1];
         strcpy(spotNameIndex[i], spotNameIndex[i+1]);
     }
     list->length--;
     printf("成功删除地点：%s\n", name);
     return 1;
 }
 int query_spot(CampusList *list, char *name) {
     int i;
     for (i = 0; i < list->length; i++) {
         if (strcmp(list->data[i].name, name) == 0) {
             printf("\n地点信息：\n");
             printf("名称：%s\n", list->data[i].name);
             printf("类别：%s\n", list->data[i].category);
             printf("描述：%s\n", list->data[i].desc);
             return 1;
         }
     }
     printf("未找到地点：%s\n", name);
     return 0;
 }
 void print_all_spots(CampusList *list) {
     if (list->length == 0) {
         printf("地点表为空\n");
         return;
     }
     printf("\n全部校园地点（共%d个）：\n", list->length);
     printf("%-20s %-10s %s\n", "名称", "类别", "描述");
     printf("----------------------------------------\n");
     for (int i = 0; i < list->length; i++) {
         printf("%-20s %-10s %s\n",
                list->data[i].name,
                list->data[i].category,
                list->data[i].desc);
     }
 }
 void free_campus(CampusList *list) {
     list->length = 0;
     printf("校园地点表内存已释放\n");
 }
 //撤销与日志
 void undo_operation()
 {
     StackElem e;
     if(!pop(&e))
     {
         printf("暂无可撤销的历史操作\n");
         return;
     }
     if(e.op_type == 1)
     {
         list.length--;
         printf("撤销【新增地点】成功：%s\n", e.spot.name);
     }
     else if(e.op_type == 2)
     {
         for(int i = list.length; i > e.index; i--)
         {
             list.data[i] = list.data[i-1];
             strcpy(spotNameIndex[i], spotNameIndex[i-1]);
         }
         list.data[e.index] = e.spot;
         strcpy(spotNameIndex[e.index], e.spot.name);
         list.length++;
         printf("撤销【删除地点】成功：%s\n", e.spot.name);
     }
 }
 void print_history()
 {
     if(op_stack.top == -1)
     {
         printf("暂无任何操作记录\n");
         return;
     }
     printf("\n操作历史日志记录：\n");
     for(int i = 0; i <= op_stack.top; i++)
     {
         if(op_stack.data[i].op_type == 1)
             printf("%d. 新增地点：%s\n", i+1, op_stack.data[i].spot.name);
         else
             printf("%d. 删除地点：%s\n", i+1, op_stack.data[i].spot.name);
     }
 }
 //===================== V3 BF KMP =====================
  int BF(char *s,char *p){
      int i=0,j=0;
      while(s[i]!='\0'&&p[j]!='\0'){
          if(s[i]==p[j]){i++;j++;}
          else{i=i-j+1;j=0;}
      }
      if(p[j]=='\0') return i-j;
      return -1;
  }
  void getNext(char *p,int next[]){
      int j=0,k=-1;next[0]=-1;
      while(p[j]!='\0'){
          if(k==-1||p[j]==p[k]){j++;k++;next[j]=k;}
          else k=next[k];
      }
  }
  int KMP(char *s,char *p,int next[]){
      int i=0,j=0;
      getNext(p,next);
      while(s[i]!='\0'&&p[j]!='\0'){
          if(j==-1||s[i]==p[j]){i++;j++;}
          else j=next[j];
      }
      if(p[j]=='\0') return i-j;
      return -1;
  }
  void classify_spot()
  {
      char cls[MAX_NAME];
      printf("请输入需要筛选的类别(教学楼/宿舍/食堂)：");
      scanf("%s",cls);
      getchar();
      int cnt = 0;
      printf("\n【%s】分类下的地点：\n",cls);
      for(int i=0; i<list.length; i++)
      {
          if(strcmp(list.data[i].category, cls) == 0)
          {
              printf("%s | %s\n",list.data[i].name,list.data[i].desc);
              cnt++;
          }
      }
      if(cnt == 0) printf("该分类暂无地点\n");
  }
  void parse_input()
  {
      char buf[MAX_DESC];
      char keyWord[] = "查询";
      char targetName[MAX_NAME]={0};
      int next[100];
      printf("请输入指令(例：查询第一食堂)：");
      fgets(buf,MAX_DESC,stdin);
      buf[strcspn(buf,"\n")]=0;
      int pos = KMP(buf,keyWord,next);
      if(pos == -1)
      {
          printf("指令格式错误！正确格式：查询+地点名称\n");
          return;
      }
      char *p = buf+pos + strlen(keyWord);
      strcpy(targetName,p);
      printf("解析成功，即将查询：%s\n",targetName);
      query_spot(&list,targetName);
  }
  //邻接矩阵初始化
  void build_adj_matrix()
  {
      for(int i=0; i<MAX_SPOT; i++)
      {
          for(int j=0; j<MAX_SPOT; j++)
          {
              if(i == j) adjMatrix[i][j] = 0;
              else adjMatrix[i][j] = INF;
          }
      }
      printf("邻接矩阵初始化完成，当前共%d个有效地点\n",list.length);
      int pos1=-1,pos2=-1;
      for(int i=0;i<list.length;i++)
      {
          if(strcmp(spotNameIndex[i],"第一教学楼")==0) pos1=i;
          if(strcmp(spotNameIndex[i],"第一食堂")==0) pos2=i;
      }
      if(pos1!=-1&&pos2!=-1)
      {
          adjMatrix[pos1][pos2]=200;
          adjMatrix[pos2][pos1]=200;
          printf("示例：第一教学楼 <-> 第一食堂 = 200米\n");
      }
  }
  //V6 新增：手动添加双向边（道路）
  void add_edge()
  {
      char name1[MAX_NAME],name2[MAX_NAME];
      int dist;
      int u=-1,v=-1;
      printf("输入起点地点名称：");
      fgets(name1,MAX_NAME,stdin);
      name1[strcspn(name1,"\n")]=0;
      printf("输入终点地点名称：");
      fgets(name2,MAX_NAME,stdin);
      name2[strcspn(name2,"\n")]=0;
      printf("输入两点之间距离(米)：");
      scanf("%d",&dist);
      getchar();
      for(int i=0;i<list.length;i++)
      {
          if(strcmp(spotNameIndex[i],name1)==0) u=i;
          if(strcmp(spotNameIndex[i],name2)==0) v=i;
      }
      if(u==-1||v==-1)
      {
          printf("起点或终点不存在\n");
          return;
      }
      adjMatrix[u][v] = dist;
      adjMatrix[v][u] = dist;
      printf("成功添加道路：%s <-> %s 距离：%d米\n",name1,name2,dist);
  }
  //===================== V4 多叉树 BFS =====================
  TreeNode* createTreeNode(const char* name){
      TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
      strcpy(node->cateName,name);
      node->childCnt = 0;
      node->spotNum = 0;
      for(int i=0;i<MAX_CHILD;i++) node->child[i]=NULL;
      return node;
  }
  void build_category_tree(){
      root = createTreeNode("东校区");
      TreeNode *p1 = createTreeNode("教学楼");
      TreeNode *p2 = createTreeNode("宿舍");
      TreeNode *p3 = createTreeNode("食堂");
      root->child[root->childCnt++] = p1;
      root->child[root->childCnt++] = p2;
      root->child[root->childCnt++] = p3;
      for(int i=0;i<list.length;i++){
          Spot s = list.data[i];
          if(strcmp(s.category,"教学楼")==0){
              p1->spotList[p1->spotNum++] = s;
          }else if(strcmp(s.category,"宿舍")==0){
              p2->spotList[p2->spotNum++] = s;
          }else if(strcmp(s.category,"食堂")==0){
              p3->spotList[p3->spotNum++] = s;
          }
      }
      printf("层级分类树构建完成：东校区->教学楼/宿舍/食堂\n");
  }
  void initQue(TreeQue *q){
      q->front = q->rear = 0;
  }
  int isQueEmpty(TreeQue *q){
      return q->front == q->rear;
  }
  void enQue(TreeQue *q,TreeNode* n){
      q->data[q->rear++] = n;
  }
  TreeNode* deQue(TreeQue *q){
      return q->data[q->front++];
  }
  void level_order_traverse(){
      if(root==NULL){
          printf("请先构建分类树！\n");
          return;
      }
      TreeQue q;
      initQue(&q);
      enQue(&q,root);
      printf("\n树形层级遍历结果\n");
      while(!isQueEmpty(&q)){
          TreeNode* cur = deQue(&q);
          printf("分类【%s】：",cur->cateName);
          for(int i=0;i<cur->spotNum;i++){
              printf("%s ",cur->spotList[i].name);
          }
          printf("\n");
          for(int i=0;i<cur->childCnt;i++){
              enQue(&q,cur->child[i]);
          }
      }
  }
  void search_by_category(){
      if(root==NULL){
          printf("请先构建分类树！\n");
          return;
      }
      char findCate[MAX_NAME];
      printf("输入要查找的分类名：");
      scanf("%s",findCate);
      getchar();
      TreeQue q;
      initQue(&q);
      enQue(&q,root);
      int findFlag = 0;
      while(!isQueEmpty(&q)){
          TreeNode* cur = deQue(&q);
          if(strcmp(cur->cateName,findCate)==0){
              findFlag=1;
              printf("\n找到分类【%s】下地点：\n",findCate);
              for(int i=0;i<cur->spotNum;i++){
                  printf("%s | %s\n",cur->spotList[i].name,cur->spotList[i].desc);
              }
              break;
          }
          for(int i=0;i<cur->childCnt;i++) enQue(&q,cur->child[i]);
      }
      if(!findFlag) printf("无此分类\n");
  }
  //===================== V5 Dijkstra 单源最短路 =====================
   void Dijkstra(int start, int dist[], int path[])
   {
       int vis[MAX_SPOT];
       int n = list.length;
       for(int i = 0; i < n; i++)
       {
           dist[i] = adjMatrix[start][i];
           vis[i] = 0;
           path[i] = start;
       }
       vis[start] = 1;
       for(int i = 1; i < n; i++)
       {
           int min_val = INF;
           int u = -1;
           for(int j = 0; j < n; j++)
           {
               if(!vis[j] && dist[j] < min_val)
               {
                   min_val = dist[j];
                   u = j;
               }
           }
           if(u == -1) break;
           vis[u] = 1;
           for(int v = 0; v < n; v++)
           {
               if(!vis[v] && adjMatrix[u][v] != INF && dist[v] > dist[u] + adjMatrix[u][v])
               {
                   dist[v] = dist[u] + adjMatrix[u][v];
                   path[v] = u;
               }
           }
       }
   }
   void show_shortest_path_dijkstra()
   {
       if(list.length == 0)
       {
           printf("暂无地点数据，无法查询路径\n");
           return;
       }
       char startName[MAX_NAME], endName[MAX_NAME];
       int startIdx = -1, endIdx = -1;
       int dist[MAX_SPOT], path[MAX_SPOT];
       int route[MAX_SPOT], routeCnt = 0;
       printf("请输入起点地点名称：");
       fgets(startName, MAX_NAME, stdin);
       startName[strcspn(startName, "\n")] = 0;
       printf("请输入终点地点名称：");
       fgets(endName, MAX_NAME, stdin);
       endName[strcspn(endName, "\n")] = 0;
       for(int i = 0; i < list.length; i++)
       {
           if(strcmp(spotNameIndex[i], startName) == 0) startIdx = i;
           if(strcmp(spotNameIndex[i], endName) == 0) endIdx = i;
       }
       if(startIdx == -1 || endIdx == -1)
       {
           printf("起点或终点不存在\n");
           return;
       }
       if(startIdx == endIdx)
       {
           printf("起点与终点为同一地点，距离0米\n");
           return;
       }
       Dijkstra(startIdx, dist, path);
       if(dist[endIdx] >= INF)
       {
           printf("两点之间无连通路径\n");
           return;
       }
       int cur = endIdx;
       while(cur != startIdx)
       {
           route[routeCnt++] = cur;
           cur = path[cur];
       }
       route[routeCnt++] = startIdx;
       printf("\nDijkstra最短导航路径（总距离：%d米）\n", dist[endIdx]);
       for(int i = routeCnt - 1; i >= 0; i--)
       {
           printf("%s", spotNameIndex[route[i]]);
           if(i > 0) printf(" -> ");
       }
       printf("\n");
   }
   //===================== V6 新增 Floyd 多源最短路径算法 =====================
   void initFloyd()
   {
       int n = list.length;
       for(int i=0;i<n;i++)
       {
           for(int j=0;j<n;j++)
           {
               floydDist[i][j] = adjMatrix[i][j];
               floydPath[i][j] = i;
           }
       }
   }
   void Floyd()
   {
       int n = list.length;
       initFloyd();
       //中间节点k
       for(int k=0;k<n;k++)
       {
           for(int i=0;i<n;i++)
           {
               for(int j=0;j<n;j++)
               {
                   if(floydDist[i][k] < INF && floydDist[k][j] < INF)
                   {
                       if(floydDist[i][j] > floydDist[i][k] + floydDist[k][j])
                       {
                           floydDist[i][j] = floydDist[i][k] + floydDist[k][j];
                           floydPath[i][j] = floydPath[k][j];
                       }
                   }
               }
           }
       }
       printf("Floyd多源最短路径预处理完成\n");
   }
   //递归打印Floyd路径
   void print_floyd_route(int i,int j)
   {
       if(i == j)
       {
           printf("%s", spotNameIndex[i]);
           return;
       }
       print_floyd_route(i, floydPath[i][j]);
       printf(" -> %s", spotNameIndex[j]);
   }
   void show_floyd_path()
   {
       char startName[MAX_NAME], endName[MAX_NAME];
       int u=-1,v=-1;
       printf("输入起点名称：");
       fgets(startName,MAX_NAME,stdin);
       startName[strcspn(startName,"\n")]=0;
       printf("输入终点名称：");
       fgets(endName,MAX_NAME,stdin);
       endName[strcspn(endName,"\n")]=0;
       for(int i=0;i<list.length;i++)
       {
           if(strcmp(spotNameIndex[i],startName)==0) u=i;
           if(strcmp(spotNameIndex[i],endName)==0) v=i;
       }
       if(u==-1||v==-1)
       {
           printf("地点不存在\n");
           return;
       }
       if(floydDist[u][v] >= INF)
       {
           printf("两点之间没有通路\n");
           return;
       }
       printf("\nFloyd多源最短路径 总距离：%d米\n", floydDist[u][v]);
       print_floyd_route(u,v);
       printf("\n");
   }
   //===================== V6 新版菜单 =====================
   void menu() {
       printf("\n========== 校园导航系统 V6.0 C++ ==========\n");
       printf("====基础地点管理====\n");
       printf("1. 添加新地点\n");
       printf("2. 删除地点\n");
       printf("3. 查询单个地点信息\n");
       printf("4. 查看全部地点列表\n");
       printf("5. 撤销上一次新增/删除操作\n");
       printf("6. 查看操作历史日志\n");
       printf("\n====字符串与分类(V3/V4)====\n");
       printf("7. 按类别筛选地点\n");
       printf("8. KMP解析自然语言指令查询\n");
       printf("9. 初始化邻接矩阵(图)\n");
       printf("10.构建多叉树分类结构\n");
       printf("11.层序遍历分类树\n");
       printf("12.按分类名称检索地点\n");
       printf("\n====图与最短路径(V5/V6新增)====\n");
       printf("13.手动添加两点之间道路距离(V6)\n");
       printf("14.Dijkstra单源最短路径查询(V5)\n");
       printf("15.Floyd多源最短路径预处理(V6)\n");
       printf("16.查询Floyd全局最短路径(V6)\n");
       printf("\n0. 退出程序\n");
       printf("==========================================\n");
       printf("请输入功能序号：");
   }
   int main() {
       setlocale(LC_ALL,"");
       init_campus(&list);
       init_stack();
       root = NULL;
       //预置测试地点
       Spot s1 = {"第一教学楼", "教学楼", "公共课教学楼", 0.0f};
       Spot s2 = {"学生宿舍A区", "宿舍", "本科生宿舍", 0.0f};
       Spot s3 = {"第一食堂", "食堂", "校园主食堂", 0.0f};
       add_spot(&list, s1);
       add_spot(&list, s2);
       add_spot(&list, s3);
       build_adj_matrix();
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
                   new_spot.distance = 0.0f;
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
               case 4: print_all_spots(&list); break;
               case 5: undo_operation(); break;
               case 6: print_history(); break;
               case 7: classify_spot(); break;
               case 8: parse_input(); break;
               case 9: build_adj_matrix(); break;
			                case 10: build_category_tree(); break;
			                case 11: level_order_traverse(); break;
			                case 12: search_by_category(); break;
			                case 13: add_edge(); break;
			                case 14: show_shortest_path_dijkstra(); break;
			                case 15: Floyd(); break;
			                case 16: show_floyd_path(); break;
			                case 0:
			                    free_campus(&list);
			                    printf("程序退出\n");
			                    return 0;
			                default:
			                    printf("无效输入，请重新选择\n");
			            }
			        }
			        return 0;
			    }
