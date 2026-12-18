/*!
@file GameStage.h
@brief ゲームステージ
*/

#pragma once
#include "stdafx.h"
#include "JoltManager.h"
#include "JoltStatic.h"
#include "ActionCamera.h"
#include "ActionCamPos.h"
#include "AnimUI.h"

namespace basecross {

	//--------------------------------------------------------------------------------------
	//	ゲームステージクラス
	//--------------------------------------------------------------------------------------
	class GameStage : public Stage
	{
		JoltManager m_jphManger; // Jolt Physics マネージャー
		JoltStatic m_static; // 動かない物(床・壁)のJoltボディ

		std::shared_ptr<SingleView> m_view;
		std::shared_ptr<MainCamera> m_camera; // カメラの取得
		std::shared_ptr<ActionCamera> m_actionCamera; // アクションカメラの取得
		
		shared_ptr<AnimUI> m_yButtonUI;
		weak_ptr<Player> m_player;

		void CreateViewLight(); //ビューの作成
		void CreatePlayer(); //プレイヤーの作成
		void LoadStage();

		bool m_isActionCamera = false; // アクションカメラを使っているかどうか

	public:
		//構築と破棄
		GameStage() :Stage(){}
		virtual ~GameStage() {}
		
		virtual void OnCreate()override; //初期化
		virtual void OnUpdate()override; //更新
		virtual void OnUpdate2() override;
		virtual void OnDraw()override; //描画

		void CreateSprite();
		void UpdateSprite();
		void TopActionCamera();

		// 動かない物のJoltボディを、いまのステージ上のオブジェクトから作り直す
		void RebuildStatic();

		bool GetIsActionCamera() const { return m_isActionCamera; } // アクションカメラを使っているかどうかのゲッター関数
	};
}
//end basecross

