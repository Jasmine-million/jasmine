#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100        
#define FILENAME "stu.bin"
typedef struct {
	char  name[20];
	int   age;
	float chinese;
	float math;
	float english;
	float avg;         
} Student;
Student stu[MAX];
int count = 0;          
void menu();
void add();
void list();
void sort();
void save();
void load();

int main() {
	load();            
	int choice;
	while (1) {
		menu();
		printf("请选择：");
		if (scanf("%d", &choice) != 1) {  
			while (getchar() != '\n');
			continue;
		}
		switch (choice) {
			case 1: add();   break;
			case 2: list();  break;
			case 3: sort();  list(); break;  
			case 0: save();  printf("已保存！\n"); return 0;
			default: puts("输入无效！");
		}
	}
}
void menu() {
	printf("\n学生成绩系统 \n");
	printf("1. 添加学生\n");
	printf("2. 显示全部\n");
	printf("3. 按平均分排序\n");
	printf("0. 退出\n");
}
void add() {
	if (count == MAX) {
		puts("人数已满，无法继续添加！");
		return;
	}
	Student *p = &stu[count];
	printf("姓名：");   scanf("%19s", p->name);
	printf("年龄：");   scanf("%d", &p->age);
	printf("语文：");   scanf("%f", &p->chinese);
	printf("数学：");   scanf("%f", &p->math);
	printf("英语：");   scanf("%f", &p->english);
	p->avg = (p->chinese + p->math + p->english) / 3.0f;
	count++;
	printf("添加成功！\n");
}
void list() {
	if (count == 0) {
		puts("暂无数据！");
		return;
	}
	puts("\n姓名\t年龄\t语文\t数学\t英语\t平均分");
	for (int i = 0; i < count; i++) {
		Student *p = &stu[i];
		printf("%s\t%d\t%.1f\t%.1f\t%.1f\t%.2f\n",
			p->name, p->age, p->chinese, p->math, p->english, p->avg);
	}
}
void sort() {
	for (int i = 0; i < count - 1; i++)
		for (int j = 0; j < count - 1 - i; j++)
			if (stu[j].avg < stu[j + 1].avg) {
		Student tmp = stu[j];
		stu[j] = stu[j + 1];
		stu[j + 1] = tmp;
	}
	puts("已按平均分降序排列！");
}
void save() {
	FILE *fp = fopen(FILENAME, "wb");
	if (!fp) {
		perror("保存失败");
		return;
	}
	fwrite(&count, sizeof(int), 1, fp);          
	fwrite(stu, sizeof(Student), count, fp);     
	fclose(fp);
}
void load() {
	FILE *fp = fopen(FILENAME, "rb");
	if (!fp) return;        
	fread(&count, sizeof(int), 1, fp);
	fread(stu, sizeof(Student), count, fp);
	fclose(fp);
}
