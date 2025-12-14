
#include "Misc/AutomationTest.h"

// -------------------------------------- //
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMyEmptyTest, "MyTest.empty", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMyEmptyTest::RunTest(const FString& Parameters)
{
	return true;
}

// -------------------------------------- //

int MyAddFunc(int a, int b)
{
	return a + b;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMyAddTest, "MyTest.add", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMyAddTest::RunTest(const FString& Parameters)
{
	int result = MyAddFunc(5, 3);
	UTEST_EQUAL("5 + 3", result, 8);

	UTEST_EQUAL_EXPR(MyAddFunc(7, 3), 10);
	return true;
}

