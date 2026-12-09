/*!
@file TitleStage.cpp
@brief タイトルステージ実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {

	//--------------------------------------------------------------------------------------
	//	ゲームステージクラス実体
	//--------------------------------------------------------------------------------------

	//ビューとライトの作成
	void TitleStage::CreateViewLight() {
		// カメラの設定
		auto camera = ObjectFactory::Create<Camera>();
		camera->SetEye(Vec3(0.0f, 10.0f, -12.0f));
		camera->SetAt(Vec3(0.0f, 0.0f, 0.0f));

		// ビューにカメラを設定
		auto view = CreateView<SingleView>();
		view->SetCamera(camera);

		//マルチライトの作成
		auto light = CreateLight<MultiLight>();
		light->SetDefaultLighting(); //デフォルトのライティングを指定
	}

	void TitleStage::OnCreate() {
		try {
			auto& app = App::GetApp();
			SoundManager::Instance().AllStopSE();
			SoundManager::Instance().PlayBGM(L"BGM_TitleStage");
			CreateViewLight();
			CreateTitleSprite();

			auto fade = AddGameObject<AnimUI>(L"ScreenOverlay", true, Vec2(1920.0f, 1080.0f), Vec2(0.0f, 0.0f));
			fade->SetColor(Col4(0.0f, 0.0f, 0.0f, 1.0f));
			fade->PlayFade(0.0f, 1.5f);
		}
		catch (...) {
			throw;
		}
	}

	void TitleStage::OnUpdate()
	{
		auto& app = App::GetApp();
		auto scene = app->GetScene<Scene>();

		auto pad = app->GetInputDevice().GetControlerVec()[0];

	}

	void TitleStage::CreateTitleSprite() {
		AddGameObject<StaticUI>(L"TitleBuak", true, Vec2(1300.0f, 800.0f), Vec2(0.0f, 0.0f));
		AddGameObject<StaticUI>(L"TitleLogo", true, Vec2(550.0f, 350.0f), Vec2(350.0f, 100.0f));
		
		auto menu = AddGameObject<MenuSelector>();
		menu->AddButton(L"StartUI", L"ToGameStage", Vec2(150.0f, 45.0f), Vec2(500.0f, -100.0f), Vec2(350.0f, -100.0f));
		menu->AddButton(L"ExitUI", L"ToTitleStage", Vec2(150.0f, 45.0f), Vec2(500.0f, -250.0f), Vec2(350.0f, -250.0f));
		menu->InitializeMenu();

		//auto Score = Player::DrawStrings();
	}

}


