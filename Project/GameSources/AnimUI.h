/*!
@file 動的UI.h
@brief 動的なUI
*/

#pragma once
#include "stdafx.h"

namespace basecross {


	//--------------------------------------------------------------------------------------
	//	class AnimUI : public Sprite;
	//--------------------------------------------------------------------------------------
	class AnimUI : public GameObject
	{
		vector<VertexPositionColorTexture> m_vertex;
		std:: shared_ptr<PCTSpriteDraw> m_draw;
		std::shared_ptr<Transform> m_transComp;

		static constexpr float DEFAULT_Z_POS = 0.0f; // デフォルトのZ位置
		static constexpr float DEFAULT_Z_SCALE = 1.0f; // デフォルトのZスケール

		wstring m_textureKey; // テクスチャキー
		bool m_alphaActive; // アルファを有効にするかどうか
		Vec2 m_startScale; // 初期スケール
		Vec2 m_startPos; // 初期位置

		Col4 m_color = Col4(1.0f); // 色の情報
		Col4 m_TargetColor = Col4(1.0f); // 目標の色の情報

		Vec2 m_currentScale; // 現在のスケール
		Vec2 m_targetScale; // 目標のスケール

		bool m_isSelected = false;//選択状態

		float m_colorLerpSpeed = 0.1f; // 色の補間速度
		float m_scaleLerpSpeed = 0.1f; // スケールの補間速度

		float m_fadeStartAlpha = 0.0f; // フェード開始時のアルファ値
		float m_fadeTargetAlpha = 0.0f; // フェード目標のアルファ値
		float m_fadeTime = 0.0f; // フェード時間
		float m_fadeDuration = 0.0f; // フェードの持続時間
		bool m_isFadePlaying = false; // フェード中かどうか

		Vec2 m_currentPosition; // 現在の位置
		Vec2 m_targetPosition; // 目標の位置
		float m_positionLerpSpeed = 0.1f; // 位置の補間速度
	public:
		// 構築と破棄
		AnimUI(const shared_ptr<Stage>& StagePtr,
			const wstring& TextureKey,
			bool AlphaActive,
			const Vec2& StartScale,
			const Vec2& StartPos);
		virtual ~AnimUI()
		{}

		virtual void OnCreate() override; // 初期化
		virtual void OnUpdate() override; // 更新
		//virtual void OnDraw() override; // 描画

		bool IsMoving() const;

		//=================================================
		// Position
		//=================================================

		void PositionLerp();
		void SetTargetPosition(const Vec2& position);

		//=================================================
		// Color
		//=================================================
		void ColorLerp();
		void SetColor(const Col4& color);
		void SetTargetColor(const Col4& color);

		const Col4& GetColor() const
		{
			return m_color;
		}

		//=================================================
		// Scale
		//=================================================	
		void ScaleLerp();
		void SetTargetScale(const Vec2& scale);

		//=================================================
		// State
		//=================================================
		
		void SetSelected(bool selected);
		bool IsSelected() const
		{
			return m_isSelected;
		}
	
		void SetGuideState(bool canSilentKill);
		//=================================================
		// UV
		//=================================================
	
		float m_UVMin = 0.0f; // UVの最小値	
		float m_UVMax = 1.0f; // UVの最大値

		//=================================================
		//Fade
		//=================================================
	
		void PlayFade(float targetAlpha, float duration);
		void FadeUpdate();

		bool IsFadePlaying() const
		{
			return m_isFadePlaying;
		}
	};

}
//end basecross
