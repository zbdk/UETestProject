
#include "Misc/AutomationTest.h"
#include "Modules/ModuleManager.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"

// -------------------------------------- //

DEFINE_SPEC(FMyEmptySpecTest, "MySpecEmptyTest", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

void FMyEmptySpecTest::Define()
{
	Describe("SpecEmptyTest", [this]()
		{
			It("should always be successful", [this]() {
				//TestEqual("true", true, true);
			});
		});
}

// -------------------------------------- //
extern int MySubFunc(int a, int b);
DEFINE_SPEC(FMyCalcSpecTest, "MyCalcSpecTest", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

void FMyCalcSpecTest::Define()
{
	Describe("MyCalcSpecTest", [this]()
		{
			for (int i = 0; i < 10; i++) {
				FString Message = FString::Printf(TEXT("%d sub 10"), i);
				It(Message, [this, i]() {
					TestEqual(TEXT("MySubFunc(i, 10)"), MySubFunc(i, 10), i - 10);
				});
			}
		});
}


// -------------------------------------- //

BEGIN_DEFINE_SPEC(FMyHttpSpecTest, "MyHttpSpecTest", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
FHttpRequestPtr Request;
FDoneDelegate OnDone;
END_DEFINE_SPEC(FMyHttpSpecTest)

void FMyHttpSpecTest::Define()
{
	Describe("ProcessRequest()", [this]() {
		BeforeEach([this]() {
			FHttpModule& HttpModule = FModuleManager::LoadModuleChecked<FHttpModule>("HTTP");
			Request = HttpModule.Get().CreateRequest();
		});

		Describe("Successful GET method", [this]() {
			BeforeEach([this] {
				Request->SetVerb(TEXT("GET"));
				Request->OnProcessRequestComplete().BindLambda(
					[this](FHttpRequestPtr HttpRequest, FHttpResponsePtr HttpResponse, bool bSuccess) {
						OnDone.Execute();
						if (!TestTrue(TEXT("bSuccess"), bSuccess))
							return;
						if (!TestEqual(TEXT("ResponseCode"), HttpResponse->GetResponseCode(), 200))
							return;
					}
				);
			});

			LatentIt("should be successful in kazaoka dot com", [this](FDoneDelegate Done) {
				FString Url = TEXT("https://kazaoka.com/");
				Request->SetURL(Url);
				OnDone = Done;
				Request->ProcessRequest();
			});
			LatentIt("should be successful in google dot com", [this](FDoneDelegate Done) {
				FString Url = TEXT("https://google.com/");
				Request->SetURL(Url);
				OnDone = Done;
				Request->ProcessRequest();
			});
			xLatentIt("should be successful in kazaoka dot com hoge", [this](FDoneDelegate Done) {
				FString Url = TEXT("https://kazaoka.com/hoge");
				Request->SetURL(Url);
				OnDone = Done;
				Request->ProcessRequest();
			});
		});

		Describe("Failed GET method", [this]() {
			BeforeEach([this] {
				Request->SetVerb(TEXT("GET"));
				Request->OnProcessRequestComplete().BindLambda(
					[this](FHttpRequestPtr HttpRequest, FHttpResponsePtr HttpResponse, bool bSuccess) {
						OnDone.Execute();
						if (!TestTrue(TEXT("bSuccess"), bSuccess))
							return;
						if (!TestEqual(TEXT("ResponseCode"), HttpResponse->GetResponseCode(), 404))
							return;
					}
				);
			});

			LatentIt("should be failed in kazaoka dot com", [this](FDoneDelegate Done) {
				FString Url = TEXT("https://kazaoka.com/hoge");
				Request->SetURL(Url);
				OnDone = Done;
				Request->ProcessRequest();
			});

		});

		Describe("Successful POST method", [this]() {
			// ...
		});

	});
}
