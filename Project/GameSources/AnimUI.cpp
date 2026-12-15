/*!
@file AnimUI.cpp
@brief 動的なUI実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {

	AnimUI::AnimUI(
		const shared_ptr<Stage>& StagePtr,
		const wstring& TextureKey,
		bool AlphaActive,
		const Vec2& StartScale,
		const Vec2& StartPos
	) :
		GameObject(StagePtr),
		m_textureKey(TextureKey),
		m_alphaActive(AlphaActive),
		m_startScale(StartScale),
		m_startPos(StartPos),
		m_currentScale(StartScale),
		m_targetScale(StartScale),
		m_currentPosition(StartPos),
		m_targetPosition(StartPos)
	{}

	//初期化
	void AnimUI::OnCreate()
	{
		AddTag(L"UI");

		m_vertex =
		{
			{
				VertexPositionColorTexture(
					Vec3(-DEFAULT_Z_SCALE, DEFAULT_Z_SCALE, DEFAULT_Z_POS),
					m_color,
					Vec2(m_UVMin, m_UVMin)
				)
			},
			{
				VertexPositionColorTexture(
					Vec3(DEFAULT_Z_SCALE, DEFAULT_Z_SCALE, DEFAULT_Z_POS),
					m_color,
					Vec2(m_UVMax, m_UVMin)
				)
			},
			{
				VertexPositionColorTexture(
					Vec3(-DEFAULT_Z_SCALE, -DEFAULT_Z_SCALE, DEFAULT_Z_POS),
					m_color,
					Vec2(m_UVMin, m_UVMax)
				)
			},
			{
				VertexPositionColorTexture(
					Vec3(DEFAULT_Z_SCALE, -DEFAULT_Z_SCALE, DEFAULT_Z_POS),
					m_color,
					Vec2(m_UVMax, m_UVMax)
				)
			}
		};

		vector <unsigned short> indices =
		{
			0, 1, 2,
			1, 3, 2
		};

		SetAlphaActive(m_alphaActive);

		auto transform = AddComponent<Transform>();

		transform->SetScale(Vec3(m_startScale.x, m_startScale.y, DEFAULT_Z_SCALE));
		transform->SetPosition(Vec3(m_startPos.x, m_startPos.y, DEFAULT_Z_POS));
		transform->SetRotation(Vec3(0.0f));

		m_draw = AddComponent<PCTSpriteDraw>(m_vertex, indices);
		m_draw->SetSamplerState(SamplerState::LinearClamp);
		m_draw->SetTextureResource(m_textureKey);
		m_draw->SetDiffuse(m_color);
	}

	bool AnimUI::IsMoving() const
	{
		float distanceX = abs(m_targetPosition.x - m_currentPosition.x);
		float distanceY = abs(m_targetPosition.y - m_currentPosition.y);
		return distanceX > 1.0f || distanceY > 1.0f;
	}

	void AnimUI::OnUpdate()
	{
		PositionLerp();
		ColorLerp();
		ScaleLerp();
		FadeUpdate();
	}
	//--------------------------------------
	// Position
	//--------------------------------------

	void AnimUI::PositionLerp()
	{
		m_currentPosition.x +=
			(m_targetPosition.x - m_currentPosition.x)
			* m_positionLerpSpeed;

		m_currentPosition.y +=
			(m_targetPosition.y - m_currentPosition.y)
			* m_positionLerpSpeed;

		auto transform = GetComponent<Transform>();

		if (transform)
		{
			transform->SetPosition(
				Vec3(m_currentPosition.x, m_currentPosition.y, DEFAULT_Z_POS
				)
			);
		}
	}

	void AnimUI::SetTargetPosition(const Vec2& position)
	{
		m_targetPosition = position;
	}

	//--------------------------------------
	// Color
	//--------------------------------------

	void AnimUI::ColorLerp()
	{
		//==========================
		// Color Lerp : 色の補間
		//==========================

		m_color.x += (m_TargetColor.x - m_color.x) * m_colorLerpSpeed;
		m_color.y += (m_TargetColor.y - m_color.y) * m_colorLerpSpeed;
		m_color.z += (m_TargetColor.z - m_color.z) * m_colorLerpSpeed;
		//m_color.w += (m_TargetColor.w - m_color.w) * m_colorLerpSpeed;

		auto draw = GetComponent<PCTSpriteDraw>();
		if (draw)
		{
			draw->SetDiffuse(m_color);
		}
	}

	void AnimUI::SetColor(const Col4& color)
	{
		m_color = color;
		m_TargetColor = color;

		auto draw = GetComponent<PCTSpriteDraw>();
		if (draw)
		{
			draw->SetDiffuse(color);
		}
	}

	void AnimUI::SetTargetColor(const Col4& color)
	{
		m_TargetColor = color;
	}

	//--------------------------------------
	// Scale
	//--------------------------------------

	void AnimUI::ScaleLerp()
	{
		//==========================
		// Scale Lerp : 拡大縮小の補間
		//==========================

		m_currentScale.x += (m_targetScale.x - m_currentScale.x) * m_scaleLerpSpeed;
		m_currentScale.y += (m_targetScale.y - m_currentScale.y) * m_scaleLerpSpeed;

		auto transform = GetComponent<Transform>();
		if (transform)
		{
			transform->SetScale(Vec3(m_currentScale.x, m_currentScale.y, DEFAULT_Z_SCALE));
		}
	}

	void AnimUI::SetTargetScale(const Vec2& scale)
	{
		m_targetScale = scale;
	}

	//--------------------------------------
	// State
	//--------------------------------------
	void AnimUI::SetSelected(bool selected)
	{
		m_isSelected = selected;

		if (selected)
		{
			SetTargetColor(
				Col4(1.0f, 1.0f, 0.5f, 1.0f)
			);

			SetTargetScale(
				Vec2(
					m_startScale.x * 1.1f,
					m_startScale.y * 1.1f
				)
			);
		}
		else
		{
			SetTargetColor(
				Col4(1.0f)
			);

			SetTargetScale(
				m_startScale
			);
		}
	}

	void AnimUI::SetGuideState(bool canSilentKill)
	{
		// 描画する画像の上下を切り替える
		float vMin = canSilentKill ? 0.5f : 0.0f;
		float vMax = canSilentKill ? 1.0f : 0.5f;

		// 左上
		m_vertex[0].textureCoordinate = Vec2(0.0f, vMin);

		// 右上
		m_vertex[1].textureCoordinate = Vec2(1.0f, vMin);

		// 左下
		m_vertex[2].textureCoordinate = Vec2(0.0f, vMax);

		// 右下
		m_vertex[3].textureCoordinate = Vec2(1.0f, vMax);

		// 頂点情報を描画に反映
		if (m_draw)
		{
			m_draw->UpdateVertices(m_vertex);
		}
	}

	//--------------------------------------
	// Fade
	//--------------------------------------

	void AnimUI::PlayFade(float targetAlpha, float duration)
	{
		m_fadeStartAlpha = m_color.w;
		m_fadeTargetAlpha = targetAlpha;
		m_fadeDuration = duration;
		m_fadeTime = 0.0f;
		m_isFadePlaying = true;
	}

	void AnimUI::FadeUpdate()
	{
		if (m_isFadePlaying)
		{
			m_fadeTime += App::GetApp()->GetElapsedTime();

			float rate = min(m_fadeTime / m_fadeDuration, 1.0f);

			m_color.w = 
				m_fadeStartAlpha + 
				(m_fadeTargetAlpha - m_fadeStartAlpha) 
				* rate;

			auto draw = GetComponent<PCTSpriteDraw>();

			if (draw)
			{
				draw->SetDiffuse(m_color);
			}

			if (rate >= 1.0f)
			{
				m_isFadePlaying = false;
			}
		}
	}
}
//end basecross
