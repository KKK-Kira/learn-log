#include <stdio.h>
#include <stdlib.h>
int	getOddSum(int n);
int add(int x, int y); //函数声明
int subtract(int x, int y); 
int	mul(int x, int y);
int divide(int x, int y);
void printMultiTable();
char getScoreLevel(int score);
// 函数声明：素数判断，传入int，返回int（1=是素数，0=不是素数）
int isPrime(int num);
int main()  
{
	//求 1 到 n 的奇数和
	int n,sum;
	printf("请输入一个正整数：");
	scanf("%d", &n);
	while (n<=0)
	{
		printf("输入错误，请输入一个正整数：");
		scanf("%d", &n);
	}
	sum = getOddSum(n);
	printf("1到%d之间的奇数和为：%d\n", n, sum);

	//测试加减乘除函数

	int choice, a, b; // choice：运算选择，a/b：两个操作数
	float res_div;    // 接收除法结果（小数）
	int res_int;      // 接收加/减/乘结果（整数）
	// 死循环：持续运行计算器，直到输入0退出
	while (1) {
		// 打印操作菜单
		printf("\n===== 简易四则运算计算器 =====\n");
		printf("1-加法  2-减法  3-乘法  4-除法  0-退出\n");
		printf("请选择运算（0-4）：");
		scanf("%d", &choice);
		// switch多分支：根据选择执行对应逻辑
		switch (choice) {
		case 0: // 选择0，退出程序
			printf("感谢使用，计算器已退出！\n");
			break; // 跳出switch
		case 1: // 加法
			printf("请输入两个操作数（以空格分隔）：");
			scanf("%d%d", &a, &b);
			res_int = add(a, b);
			printf("%d + %d = %d\n", a, b, res_int);
			break;
		case 2: // 减法
			printf("请输入两个操作数（以空格分隔）：");
			scanf("%d%d", &a, &b);
			res_int = sub(a, b);
			printf("%d - %d = %d\n", a, b, res_int);
			break;
		case 3: // 乘法
			printf("请输入两个操作数（以空格分隔）：");
			scanf("%d%d", &a, &b);
			res_int = mul(a, b);
			printf("%d × %d = %d\n", a, b, res_int);
			break;
		case 4: // 除法（需处理除数为0）
			printf("请输入两个操作数（以空格分隔，前数÷后数）：");
			scanf("%d%d", &a, &b);
			if (b == 0) { // 异常判断：除数为0，无法计算
				printf("错误！除数不能为0，本次计算失败！\n");
				break;
			}
			res_div = div_calc(a, b);
			printf("%d ÷ %d = %.2f\n", a, b, res_div); // 保留2位小数
			break;
		default: // 输入1-4以外的数，提示错误
			printf("选择错误！请输入0-4之间的数字\n");
			break;
		}

		if (choice == 0) { // 选择0时，跳出while循环，程序结束
			break;
		}
	}

	//九九乘法表
	printf("标准九九乘法表：\n");
	printMultiTable();

	//成绩等级评定
	int score;
	int countA = 0, countB = 0, countC = 0, countD = 0;
	char level;//接收返回的成绩等级

	printf("请输入学生成绩（0-100），输入负数结束：\n");
	do
	{
		printf("成绩：");
		scanf("%d", &score);
		if (score < 0)
			break;
		if (score > 100)
		{
			printf("输入错误，请输入0-100之间的成绩。\n");
			continue;
		}
		level = getScoreLevel(score);
		printf("成绩等级：%c\n", level);
		switch (level)
		{
		case 'A':
			countA++;
			break;
		case 'B':
			countB++;
			break;
		case 'C':
			countC++;
			break;
		case 'D':
			countD++;
			break;
		}
	} while (1);
	// 打印统计结果
	printf("\n===== 成绩等级统计结果 =====\n");
	printf("A等级（90-100）：%d人\n", countA);
	printf("B等级（80-89）：%d人\n", countB);
	printf("C等级（70-79）：%d人\n", countC);
	printf("D等级（60-69）：%d人\n", countD);
	printf("E等级（0-59）：%d人\n", countE);
	printf("总录入人数：%d人\n", countA + countB + countC + countD + countE);
	
	//素数素数判断与遍历
	int m, n; // 遍历的起始值和结束值（m < n）
	int primeCount = 0; // 素数个数计数器，初始化为0

	printf("请输入两个正整数m和n（要求m < n），遍历输出m~n之间的所有素数：\n");
	printf("请输入m：");
	scanf("%d", &m);
	printf("请输入n：");
	scanf("%d", &n);

	// 输入验证：m/n非正整数 或 m >= n，提示错误并退出程序
	if (m <= 0 || n <= 0 || m >= n) {
		printf("输入错误！请保证m和n为正整数且m < n！\n");
		return 1; // 返回非0值，表示程序异常退出
	}

	printf("\n%d~%d之间的素数为：", m, n);
	// for循环遍历m~n的所有数
	for (int i = m; i <= n; i++) {
		// 调用素数判断函数，返回1则是素数
		if (isPrime(i) == 1) {
			printf("%d ", i); // 打印素数
			primeCount++;     // 计数器累加
		}
	}

	// 打印统计结果，处理无素数的情况
	if (primeCount == 0) {
		printf("无素数");
	}
	printf("\n%d~%d之间的素数总个数：%d\n", m, n, primeCount);

	return 0;
	
}
//求 1 到 n 的奇数和的函数定义
int	getOddSum(int n)
{
	int total= 0;
	for (int i = 1; i <= n; i += 2)
	{
		if (i % 2 != 0) {
			total += i; // 奇数则累加到total，等价于 total = total + i
		}
	}
	return	total;
}
//加法函数定义
int add(int x, int y)
{
	return x + y;
}
//减法函数定义
int subtract(int x, int y)
{
	return x - y;
}
//乘法函数定义
int	mul(int x, int y)
{
	return x * y;
}
//除法函数定义
int	divide(int x, int y)
{
	if (y != 0)
		return x / y;
	else
	{
		printf("除数不能为零！\n");
		exit(EXIT_FAILURE); //退出程序，EXIT_FAILURE表示异常退出
	}
}

//九九乘法表函数定义
void printMultiTable()
{
	for (int i = 1; i <= 9; i++) {
		for (int j = 1; j <= i; j++) {
			printf("%2d×%2d=%2d\t ", j, i, i * j);
		}
		printf("\n");
	}
}

// 函数定义：成绩等级判定，单一职责（只判断，不打印/统计）
char getScoreLevel(int score) {
	if (score >= 90 && score <= 100) {
		return 'A';
	}
	else if (score >= 80 && score < 90) {
		return 'B';
	}
	else if (score >= 70 && score < 80) {
		return 'C';
	}
	else if (score >= 60 && score < 70) {
		return 'D';
	}
	else { // 0<=score<60
		return 'E';
	}
}

// 函数定义：素数判断核心逻辑，做了循环优化（到sqrt(num)）
int isPrime(int num) {
	// 第一步：排除小于等于1的数（素数定义：大于1的自然数）
	if (num <= 1) {
		return 0;
	}
	// 第二步：遍历2~sqrt(num)，判断是否有公约数
	// sqrt(num)返回double，强制转换为int，减少循环次数
	for (int i = 2; i <= (int)sqrt(num); i++) {
		// 若能被整除，说明有其他约数，不是素数
		if (num % i == 0) {
			return 0;
		}
	}
	// 循环结束未找到公约数，是素数
	return 1;
}