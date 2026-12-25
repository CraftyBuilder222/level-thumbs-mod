#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/TextArea.hpp>
#include <Geode/utils/function.hpp>
#include <string>

class ConfirmAlertLayer : public geode::Popup {
protected:
    geode::Function<void(bool)> m_callback;
    bool m_noBtnTriggered = false;
    bool m_btn1Triggered = false;
    bool m_btn2Triggered = false;
    cocos2d::CCMenu* m_buttonMenu = nullptr;
    cocos2d::CCLayerColor* m_backgroundLayer = nullptr;
    cocos2d::CCSprite* m_bgSprite = nullptr;
    cocos2d::CCLabelBMFont* m_titleLabel = nullptr;
    geode::ScrollLayer* m_scrollLayer = nullptr;
    cocos2d::CCPoint m_scrollPos;
    cocos2d::CCSize m_scrollSize;
    bool m_scrollAble = false;
    bool m_disableUZ = false;
    bool m_noElasticity = false;
    bool m_forcePrio = true;

    bool init(
        geode::Function<void(bool)> callback,
        char const* title, std::string caption,
        char const* button1, char const* button2,
        float width, float height, bool scroll, float textScale,
        bool isMD, float offSet, bool disableUZ
    ) {
        if (!Popup::init(width, height))
            return false;

        m_callback = std::move(callback);
        m_scrollAble = scroll;
        m_disableUZ = disableUZ;

        setTitle(title);

        m_buttonMenu = cocos2d::CCMenu::create();
        m_buttonMenu->setPosition({0, 0});
        m_mainLayer->addChild(m_buttonMenu, 10);

        if (m_forcePrio) {
            cocos2d::CCTouchDispatcher::get()->registerForcePrio(this, 2, 0);
        }

        if (scroll) {
            m_scrollSize = cocos2d::CCSize{width - 40.f, height - 110.f};
            m_scrollPos = cocos2d::CCPoint{20.f, 65.f};
            m_scrollLayer = geode::ScrollLayer::create(m_scrollSize);
            m_scrollLayer->setPosition(m_scrollPos);

            auto area = geode::MDTextArea::create(caption, m_scrollSize);
            m_scrollLayer->m_contentLayer->addChild(area);
            m_scrollLayer->m_contentLayer->setContentSize(area->getContentSize());
            m_scrollLayer->moveToTop();
            m_mainLayer->addChild(m_scrollLayer);
        } else if (isMD) {
            auto area = geode::MDTextArea::create(caption, {width - 40.f, height - 110.f});
            area->setPosition({width / 2.f, height / 2.f + offSet});
            m_mainLayer->addChild(area);
        } else {
            auto label = cocos2d::CCLabelBMFont::create(caption.c_str(), "chatFont.fnt");
            label->setScale(textScale);
            label->setPosition({width / 2.f, height / 2.f + offSet});
            m_mainLayer->addChild(label);
        }

        if (button1) {
            auto spr1 = ButtonSprite::create(button1);
            auto btn1 = CCMenuItemSpriteExtra::create(
                spr1, this, menu_selector(ConfirmAlertLayer::onBtn1)
            );
            btn1->setPosition({width / 2.f - (button2 ? 65.f : 0.f), 32.f});
            m_buttonMenu->addChild(btn1);
        }

        if (button2) {
            auto spr2 = ButtonSprite::create(button2);
            auto btn2 = CCMenuItemSpriteExtra::create(
                spr2, this, menu_selector(ConfirmAlertLayer::onBtn2)
            );
            btn2->setPosition({width / 2.f + (button1 ? 65.f : 0.f), 32.f});
            m_buttonMenu->addChild(btn2);
        }

        return true;
    }

    void onBtn1(CCObject*) {
        m_btn1Triggered = true;
        if (m_callback) m_callback(false);
        onClose(nullptr);
    }

    void onBtn2(CCObject*) {
        m_btn2Triggered = true;
        if (m_callback) m_callback(true);
        onClose(nullptr);
    }

    void keyBackClicked() override {
        if (m_disableUZ) return;
        m_noBtnTriggered = true;
        if (m_callback) m_callback(false);
        Popup::keyBackClicked();
    }

public:
    static ConfirmAlertLayer* create(
        geode::Function<void(bool)> callback, char const* title, std::string caption, char const* button1,
        char const* button2, float width = 360.f, float height = 220.f, bool scroll = false,
        float textScale = 0.8f, bool isMD = false, float offSet = 0.f, bool disableUZ = false
    ) {
        auto ret = new ConfirmAlertLayer();
        if (ret->init(
            std::move(callback), title, std::move(caption), button1, button2,
            width, height, scroll, textScale, isMD, offSet, disableUZ
        )) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    static ConfirmAlertLayer* createRulesPopup(
        geode::Function<void(bool)> callback, char const* title, std::string caption, char const* button1,
        char const* button2, float width = 420.f, float height = 260.f
    ) {
        return create(
            std::move(callback), title, std::move(caption), button1, button2,
            width, height, true, 0.8f, true, 0.f, false
        );
    }
};
