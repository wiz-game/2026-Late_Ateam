/*!
@file TitleStage.h
@brief ゲームステージ
*/

#pragma once
#include "stdafx.h"

namespace basecross {
	class AnimUI;
	class MenuSelector;
	//--------------------------------------------------------------------------------------
	//	ゲームステージクラス
	//--------------------------------------------------------------------------------------
	class TitleStage : public Stage
	{
		shared_ptr<AnimUI> m_fadeScreen;
		shared_ptr<MenuSelector> m_menu;

		void CreateViewLight(); //ビューの作成

		void CreateTitleSprite();

	private:
		enum class TitleState
		{
			FadeOut,
			SlideIn,
			WailInput,
			FadeIn,
			SceneChange,
			Completed
		};

		TitleState m_state;

	public:
		//構築と破棄
		TitleStage() :Stage() {}
		virtual ~TitleStage() {}

		virtual void OnCreate()override; //初期化
		virtual void OnUpdate()override; //更新

	};

}
//end basecross
