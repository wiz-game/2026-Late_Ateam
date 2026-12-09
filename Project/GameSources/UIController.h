/*!
@file Contorler.h
@brief UIのコントローラ
*/

#pragma once
#include "stdafx.h"
#include "AnimUI.h"
#include "StaticUI.h"

namespace basecross {

	enum class MenuInput
	{
		Up,
		Down,
		Decision
	};

	struct MenuButtion
	{
		wstring TextureKey;
		wstring EventName;

		Vec2 Scale;
		Vec2 StartPos;
		Vec2 Position;

		weak_ptr<AnimUI> UI;
	};

	//--------------------------------------------------------------------------------------
	//	class InputManager : public GameObject;
	//--------------------------------------------------------------------------------------
	class InputManager : public GameObject
	{
	public:
		InputManager(const shared_ptr<Stage>& stage) :
			GameObject(stage){}

		bool Chack(MenuInput input) const;
	};

	//--------------------------------------------------------------------------------------
	//	class MenuSelector : public GameObject;
	//--------------------------------------------------------------------------------------

	class MenuSelector : public GameObject
	{
	private:
		static const Vec2 FRAME_OFFSET;

		constexpr static float FRAME_SIZE_X = 375.0f;
		constexpr static float FRAME_SIZE_Y = 230.0f;

		vector<MenuButtion> m_buttons;

		shared_ptr<InputManager> m_input;
		weak_ptr<StaticUI> m_selectFrame;

		int m_selectIndex = 0;

	public:
		MenuSelector(const shared_ptr<Stage>& stage):
			GameObject(stage),
			m_selectIndex(0)
		{}

		void OnCreate() override;
		void OnUpdate() override;

		void AddButton(
			const wstring& texture,
			const wstring& evventName,
			const Vec2& scale,
			const Vec2& StartPos,
			const Vec2& position
		);

		void InitializeMenu();

	private:
		void UpdateSelection();
		void StartSlideIn();
	};

}
//end basecross
