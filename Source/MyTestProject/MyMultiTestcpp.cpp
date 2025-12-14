#include "Misc/AutomationTest.h"

int MySubFunc(int a, int b)
{
	if (a == 8 && b == 10) {
		return 0; //bug
	}
	return a - b;
}

IMPLEMENT_COMPLEX_AUTOMATION_TEST(FMyMultiSubTest, "MyTest.multi_sub", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)



void FMyMultiSubTest::GetTests(TArray<FString>& OutBeautifiedNames, TArray <FString>& OutTestCommands) const
{
	OutBeautifiedNames.Add(TEXT("8 - 3"));
	OutTestCommands.Add(TEXT("8 3"));

	OutBeautifiedNames.Add(TEXT("4 - 14"));
	OutTestCommands.Add(TEXT("4 14"));
}

bool FMyMultiSubTest::RunTest(const FString& Parameters)
{
	FString Left, Right;
	UTEST_TRUE_EXPR(Parameters.Split(TEXT(" "), &Left, &Right));
	{
		int32 a, b;
		UTEST_TRUE_EXPR(LexTryParseString(a, *Left));
		UTEST_TRUE_EXPR(LexTryParseString(b, *Right));

		UTEST_EQUAL_EXPR(MySubFunc(a, b), a - b);
	}
	return true;
}