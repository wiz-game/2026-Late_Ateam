/*!
@file GameOverStage.cpp
@brief ゲームオーバーステージ実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {

	//--------------------------------------------------------------------------------------
	//	ゲームオーバーステージクラス実体
	//--------------------------------------------------------------------------------------

	//ビューとライトの作成
	void GameOverStage::CreateViewLight() {
		// カメラの設定
		auto camera = ObjectFactory::Create<Camera>();
		camera->SetEye(Vec3(0.0f, 8.0f, -8.0f));
		camera->SetAt(Vec3(0.0f, 0.0f, 0.0f));

		// ビューにカメラを設定
		auto view = CreateView<SingleView>();
		view->SetCamera(camera);

		//マルチライトの作成
		auto light = CreateLight<MultiLight>();
		light->SetDefaultLighting(); //デフォルトのライティングを指定
	}

	void GameOverStage::OnCreate() {
		try {
			//ビューとライトの作成
			SoundManager::Instance().PlaySE(L"SE_GameOver", false);
			CreateViewLight();
			CreateGameOverSprite();

			auto PtrScene = App::GetApp()->GetScene<Scene>();
			PtrScene->SetStageNum(1);


		}
		catch (...) {
			throw;
		}
	}

	void GameOverStage::OnUpdate()
	{
		auto& app = App::GetApp();
		auto scene = app->GetScene<Scene>();

		if (m_sceneChanging || !m_menu)
		{
			return;
		}

		if (m_menu->IsDecided())
		{
			m_sceneChanging = true;

			PostEvent(
				0.0f,
				GetThis<ObjectInterface>(),
				scene,
				m_menu->GetDecidedEventName()
			);
		}
	}

	void GameOverStage::CreateGameOverSprite() {
		AddGameObject<StaticUI>(L"MissionFail", true, Vec2(800.0f, 350.0f), Vec2(0.0f, 200.0f));
		m_menu = AddGameObject<MenuSelector>();
		m_menu->AddButton(L"Retry", L"ToGameStage", Vec2(150.0f, 45.0f), Vec2(0.0f, -100.0f), Vec2(0.0f, -100.0f));
		m_menu->AddButton(L"ToTitle", L"ToTitleStage", Vec2(150.0f, 45.0f), Vec2(0.0f, -250.0f), Vec2(0.0f, -250.0f));
		m_menu->InitializeMenu();
		m_menu->SetInputEnabled(true);
	}

}
//end basecross
