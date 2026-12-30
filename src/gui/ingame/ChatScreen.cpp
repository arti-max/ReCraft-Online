#include "gui/ingame/ChatScreen.hpp"
#include "gui/ingame/ChatGui.hpp"
#include "CrossCraft.hpp"
#include "net/packet/ChatMessagePacket.hpp"
#include <GLFW/glfw3.h>

static void appendUtf8(std::string& out, unsigned int cp) {
    if (cp < 0x80) {
        out += static_cast<char>(cp);
    } else if (cp < 0x800) {
        out += static_cast<char>(0xC0 | (cp >> 6));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        out += static_cast<char>(0xE0 | (cp >> 12));
        out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    }
}

std::string trim(const std::string& str) {
    const std::string& whitespace = " \t";
    const auto strBegin = str.find_first_not_of(whitespace);
    if (strBegin == std::string::npos) return "";

    const auto strEnd = str.find_last_not_of(whitespace);
    const auto strRange = strEnd - strBegin + 1;

    return str.substr(strBegin, strRange);
}

ChatScreen::ChatScreen() {
    this->message = "";
}

void ChatScreen::init() {
    Keyboard::enableRepeatEvents(true);
}

void ChatScreen::onClose() {
    Keyboard::enableRepeatEvents(false);
}

void ChatScreen::render(int xMouse, int yMouse) {
    this->fill(2, this->height - 14, this->width - 2, this->height - 2, -2147483648);

    ChatGui* chat = this->cc->chatGui;

    if (chat) {
        int yPos = this->height - 30;

        for (int i = 0; i < chat->messages.size() && i <= 18; ++i) {
            this->cc->font->drawShadow(chat->messages[i].text.c_str(), 2, yPos, 0xFFFFFFFF);

            yPos -= 10;
        }
    }

    std::string textToDraw = "> " + this->message;

    if ((this->tickCount / 6) % 2 == 0) {
        textToDraw += "_";
    }

    this->drawString(textToDraw.c_str(), 4, this->height - 12, 0xE0E0E0);
}

void ChatScreen::keyPressed(unsigned int eventCharacter, int eventKey) {
    if (this->inputDelay > 0) {
        return;
    }

    if (eventKey == GLFW_KEY_ESCAPE) {
        this->cc->setScreen(nullptr);
        return;
    }

    if (eventKey == GLFW_KEY_ENTER) {
        std::string trimmed_message = trim(this->message); 
        if (!trimmed_message.empty()) {
            ChatMessagePacket* packet = new ChatMessagePacket(trimmed_message);
            this->cc->client->sendPacket(packet);
        }
        this->cc->setScreen(nullptr);
        return;
    }

    if (eventKey == GLFW_KEY_BACKSPACE && !this->message.empty()) {
        while (!this->message.empty() && (this->message.back() & 0xC0) == 0x80) {
            this->message.pop_back();
        }
        if (!this->message.empty()) {
            this->message.pop_back();
        }
    }
    
    if (static_cast<unsigned int>(eventCharacter) >= 0x20 &&
        static_cast<unsigned int>(eventCharacter) != 0x7F && this->message.length() < 64) {
        appendUtf8(this->message, eventCharacter);
    }
}

void ChatScreen::addText(std::string txt) {
    Logger::logf(PREFIX_DEBUG, "CHAT SCREEN: %s\n", txt.c_str());
    if (this->message.length() + txt.length() < 64) {
        this->message += (txt + " ");
    }
}

void ChatScreen::tick() {
    this->tickCount++;
    if (this->inputDelay > 0) {
        this->inputDelay--;
    }
}
