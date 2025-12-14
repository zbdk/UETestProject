#include "Misc/AutomationTest.h"
#include "Modules/ModuleManager.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Logging/LogMacros.h"

// -------------------------------------- //

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMyHttpSyncTest, "MyHttpTest.sync", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMyHttpSyncTest::RunTest(const FString& Parameters)
{
	FHttpModule& HttpModule = FModuleManager::LoadModuleChecked<FHttpModule>("HTTP");
	FString Url = TEXT("https://kazaoka.com/");

	FHttpRequestPtr Request = HttpModule.Get().CreateRequest();
	Request->SetURL(Url);
	Request->SetVerb(TEXT("GET"));
	Request->ProcessRequestUntilComplete();

	UTEST_VALID_EXPR(Request->GetResponse());
	UTEST_EQUAL_EXPR(Request->GetResponse()->GetResponseCode(), 200);
	UE_LOG(LogTemp, Log, TEXT("%s"), *Request->GetResponse()->GetContentAsString());

	return true;
}


// -------------------------------------- //

DEFINE_LATENT_AUTOMATION_COMMAND_ONE_PARAMETER(FWaitHttpLatentCommand, FHttpRequestPtr, Request);

bool FWaitHttpLatentCommand::Update()
{
	bool bComplete = false;
	
	switch (Request->GetStatus())
	{
	case EHttpRequestStatus::Failed:
		UE_LOG(LogTemp, Error, TEXT("HTTP request failed."));
		bComplete = true;
		break;
	case EHttpRequestStatus::Succeeded:
		UE_LOG(LogTemp, Log, TEXT("HTTP request succeeded."));
		bComplete = true;
		break;
	default:
		break;
	}

	return bComplete;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMyHttpAsyncTest, "MyHttpTest.async", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMyHttpAsyncTest::RunTest(const FString& Parameters)
{
	FHttpModule& HttpModule = FModuleManager::LoadModuleChecked<FHttpModule>("HTTP");
	FString Url = TEXT("https://kazaoka.com/");

	FHttpRequestPtr Request = HttpModule.Get().CreateRequest();
	Request->SetURL(Url);
	Request->SetVerb(TEXT("GET"));
	Request->OnProcessRequestComplete().BindLambda(
		[](FHttpRequestPtr HttpRequest, FHttpResponsePtr HttpResponse, bool bSuccess)
		{
			if (bSuccess) {
				UE_LOG(LogTemp, Log, TEXT("HTTP request succeeded."));
				UE_LOG(LogTemp, Log, TEXT("%s"), *HttpResponse->GetContentAsString());
			}
			else {
				UE_LOG(LogTemp, Error, TEXT("HTTP request failed."));
			}
		});
	Request->ProcessRequest();

	ADD_LATENT_AUTOMATION_COMMAND(FWaitHttpLatentCommand(Request));

	return true;
}
