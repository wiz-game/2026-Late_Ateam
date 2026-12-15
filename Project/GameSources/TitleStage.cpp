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

			m_fadeScreen = AddGameObject<AnimUI>(L"ScreenOverlay", true, Vec2(1920.0f, 1080.0f), Vec2(0.0f, 0.0f));
			m_fadeScreen->SetColor(Col4(0.0f, 0.0f, 0.0f, 1.0f));
			m_fadeScreen->PlayFade(0.0f, 1.5f);
			m_fadeScreen->SetDrawLayer(5);

			m_state = TitleState::FadeOut;
		}
		catch (...) {
			throw;
		}
	}

	void TitleStage::OnUpdate()
	{
		auto& app = App::GetApp();
		auto scene = app->GetScene<Scene>();

		switch (m_state)
		{
		case TitleState::FadeOut:
			if (!m_fadeScreen->IsFadePlaying())
			{
				m_menu->PlaySlideIn();
				m_state = TitleState::SlideIn;
			}
			break;
		case TitleState::SlideIn:
			if (m_menu->IsAnimationFinisehed())
			{
				m_menu->RefreshSelection();
				m_menu->SetInputEnabled(true);
				m_state = TitleState::WailInput;
			}
			break;
		case TitleState::WailInput:
			if (m_menu->IsDecided())
			{
				m_menu->SetInputEnabled(false);
				m_fadeScreen->PlayFade(1.0f, 1.5f);
				m_state = TitleState::FadeIn;
			}
			break;
		case TitleState::FadeIn:
			if (!m_fadeScreen->IsFadePlaying())
			{
				m_state = TitleState::SceneChange;
			}
			break;

		case TitleState::SceneChange:
			{
				PostEvent(
					0.0f,
					GetThis<ObjectInterface>(),
					scene,
					m_menu->GetDecidedEventName()
				);

				m_state = TitleState::Completed;
				break;
			}

		case TitleState::Completed:
			break;
			
		}

	}

	void TitleStage::CreateTitleSprite() {
		AddGameObject<StaticUI>(L"TitleBuak", true, Vec2(1300.0f, 800.0f), Vec2(0.0f, 0.0f));
		AddGameObject<StaticUI>(L"TitleLogo", true, Vec2(550.0f, 350.0f), Vec2(350.0f, 100.0f));
		
		m_menu = AddGameObject<MenuSelector>();

		m_menu->AddButton(L"StartUI", L"ToGameStage", Vec2(150.0f, 45.0f), Vec2(1000.0f, -100.0f), Vec2(350.0f, -100.0f));
		m_menu->AddButton(L"ExitUI", L"ToTitleStage", Vec2(150.0f, 45.0f), Vec2(1000.0f, -250.0f), Vec2(350.0f, -250.0f));
		m_menu->InitializeMenu();
		m_menu->SetInputEnabled(false);

		//auto Score = Player::DrawStrings();
	}

}


