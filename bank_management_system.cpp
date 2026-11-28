#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

// ---------------- YOUR DATA & LOGIC ----------------
using namespace std;

string accountNumbers[1000];
string fullNames[1000];
string addresses[1000];
string phones[1000];
string emails[1000];
double balances[1000];
string accountTypes[1000];
int accountCount = 0;

bool Digit(char c) { return (c >= '0' && c <= '9'); }
bool Alpha(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }

string UppCase(const string& str) {
    string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        if (result[i] >= 'a' && result[i] <= 'z')
            result[i] = result[i] - 'a' + 'A';
    }
    return result;
}

bool ValidPhone(const string& phone) {
    if (phone.length() != 10) return false;
    for (char c : phone) if (!Digit(c)) return false;
    return true;
}

bool ValidEmail(const string& email) {
    bool at = false, dot = false;
    int atPos = -1;
    for (int i = 0; i < (int)email.size(); ++i) {
        if (email[i] == '@') { at = true; atPos = i; }
        if (email[i] == '.' && at && i > atPos + 1) dot = true;
    }
    return at && dot && atPos > 0;
}

void saveToFile() {
    ofstream out("accounts.txt");
    if (!out) return;
    for (int i = 0; i < accountCount; i++) {
        out << accountNumbers[i] << '\n';
        out << fullNames[i] << '\n';
        out << addresses[i] << '\n';
        out << phones[i] << '\n';
        out << emails[i] << '\n';
        out << accountTypes[i] << '\n';
        out << balances[i] << '\n';
    }
}

void loadFromFile() {
    ifstream in("accounts.txt");
    if (!in) {
        accountCount = 0;
        return;
    }
    accountCount = 0;
    while (accountCount < 1000 &&
        getline(in, accountNumbers[accountCount])) {
        getline(in, fullNames[accountCount]);
        getline(in, addresses[accountCount]);
        getline(in, phones[accountCount]);
        getline(in, emails[accountCount]);
        getline(in, accountTypes[accountCount]);
        in >> balances[accountCount];
        string temp; getline(in, temp);
        accountCount++;
    }
}

// ---------------- SIMPLE GUI ELEMENTS (SFML 2.6 SAFE) ----------------

struct Button {
    sf::RectangleShape shape;
    sf::Text label;
    sf::Color normalColor;
    sf::Color hoverColor;

    Button() {}

    Button(const sf::Font& font, const std::string& text, sf::Vector2f pos, sf::Vector2f size,
        sf::Color bg, sf::Color hover, unsigned int charSize = 22) {
        normalColor = bg;
        hoverColor = hover;
        shape.setSize(size);
        shape.setPosition(pos);
        shape.setFillColor(normalColor);
        shape.setOutlineThickness(2.f);
        shape.setOutlineColor(sf::Color(0, 0, 0, 80));

        label.setFont(font);
        label.setString(text);
        label.setCharacterSize(charSize);
        label.setFillColor(sf::Color::White);
        sf::FloatRect bounds = label.getLocalBounds();
        label.setPosition(
            pos.x + (size.x - bounds.width) / 2.f - bounds.left,
            pos.y + (size.y - bounds.height) / 2.f - bounds.top - 4.f
        );
    }

    void updateHover(const sf::Vector2f& mousePos) {
        if (shape.getGlobalBounds().contains(mousePos))
            shape.setFillColor(hoverColor);
        else
            shape.setFillColor(normalColor);
    }

    bool isClicked(const sf::Vector2f& mousePos, sf::Event::MouseButtonEvent btn) {
        if (btn.button == sf::Mouse::Left &&
            shape.getGlobalBounds().contains(mousePos)) {
            return true;
        }
        return false;
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);
        window.draw(label);
    }
};

struct TextBox {
    sf::RectangleShape box;
    sf::Text text;
    bool selected = false;
    std::string content;
    std::size_t maxChars = 40;
    bool numericOnly = false;

    TextBox() {}

    TextBox(const sf::Font& font, sf::Vector2f pos, sf::Vector2f size,
        unsigned int charSize = 20) {
        box.setSize(size);
        box.setPosition(pos);
        box.setFillColor(sf::Color(35, 37, 48));
        box.setOutlineThickness(2.f);
        box.setOutlineColor(sf::Color(80, 200, 200));

        text.setFont(font);
        text.setCharacterSize(charSize);
        text.setFillColor(sf::Color::White);
        text.setPosition(pos.x + 8.f, pos.y + 6.f);
    }

    void setNumericOnly(bool v) { numericOnly = v; }

    void handleClick(const sf::Vector2f& mousePos) {
        if (box.getGlobalBounds().contains(mousePos))
            selected = true;
        else
            selected = false;

        box.setOutlineColor(selected ? sf::Color(0, 200, 200)
            : sf::Color(80, 200, 200));
    }

    void handleText(sf::Uint32 unicode) {
        if (!selected) return;
        if (unicode == 8) { // backspace
            if (!content.empty()) content.pop_back();
        }
        else if (unicode >= 32 && unicode < 128) { // printable ASCII
            char ch = static_cast<char>(unicode);
            if (numericOnly && !(ch >= '0' && ch <= '9') && ch != '.') return;
            if (content.size() < maxChars)
                content.push_back(ch);
        }
        text.setString(content);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(box);
        window.draw(text);
    }

    std::string getString() const { return content; }
    void setString(const std::string& s) { content = s; text.setString(content); }
};

// ----------------- BANK SCENES -----------------

enum class Screen {
    MainMenu,
    CreateAccount,
    DisplayAccounts,
    UpdateAccount,
    DeleteAccount,
    Deposit,
    Withdraw,
    Search
};

// Forward declarations
void runMainMenu(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen, bool& shouldExit);
void runCreateAccount(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen);
void runDisplayAccounts(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen);
void runUpdateAccount(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen);
void runDeleteAccount(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen);
void runDeposit(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen);
void runWithdraw(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen);
void runSearch(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen);

// ----------------------- MAIN -----------------------

const sf::Color BG_COLOR(24, 26, 34);
const sf::Color PANEL_COLOR(40, 44, 60);
const sf::Color ACCENT(0, 180, 180);
const sf::Color ACCENT_HOVER(0, 210, 210);

int main() {
    loadFromFile();

    sf::RenderWindow window(sf::VideoMode(1280, 720), "Bank Management System",
        sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Error: Could not load font (arial.ttf)\n";
        return 1;
    }

    Screen currentScreen = Screen::MainMenu;
    bool shouldExit = false;

    while (window.isOpen() && !shouldExit) {
        switch (currentScreen) {
        case Screen::MainMenu:       runMainMenu(window, font, currentScreen, shouldExit); break;
        case Screen::CreateAccount:  runCreateAccount(window, font, currentScreen); break;
        case Screen::DisplayAccounts:runDisplayAccounts(window, font, currentScreen); break;
        case Screen::UpdateAccount:  runUpdateAccount(window, font, currentScreen); break;
        case Screen::DeleteAccount:  runDeleteAccount(window, font, currentScreen); break;
        case Screen::Deposit:        runDeposit(window, font, currentScreen); break;
        case Screen::Withdraw:       runWithdraw(window, font, currentScreen); break;
        case Screen::Search:         runSearch(window, font, currentScreen); break;
        }
    }

    saveToFile();
    return 0;
}

// ----------------- MAIN MENU -----------------

void runMainMenu(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen, bool& shouldExit) {
    sf::RectangleShape titleBar(sf::Vector2f(window.getSize().x - 80.f, 80.f));
    titleBar.setPosition(40.f, 30.f);
    titleBar.setFillColor(PANEL_COLOR);
    titleBar.setOutlineThickness(2.f);
    titleBar.setOutlineColor(ACCENT);

    sf::Text title;
    title.setFont(font);
    title.setString("Bank Management System");
    title.setCharacterSize(36);
    title.setFillColor(sf::Color::White);
    sf::FloatRect tBounds = title.getLocalBounds();
    title.setPosition(
        titleBar.getPosition().x + (titleBar.getSize().x - tBounds.width) / 2.f - tBounds.left,
        titleBar.getPosition().y + (titleBar.getSize().y - tBounds.height) / 2.f - tBounds.top - 8.f
    );

    sf::RectangleShape menuPanel(sf::Vector2f(420.f, 520.f));
    menuPanel.setPosition(80.f, 140.f);
    menuPanel.setFillColor(PANEL_COLOR);
    menuPanel.setOutlineThickness(2.f);
    menuPanel.setOutlineColor(ACCENT);

    std::vector<Button> buttons;
    float bx = menuPanel.getPosition().x + 40.f;
    float by = menuPanel.getPosition().y + 40.f;
    sf::Vector2f bsize(340.f, 50.f);
    float gap = 15.f;

    buttons.emplace_back(font, "Create New Account", sf::Vector2f(bx, by), bsize, ACCENT, ACCENT_HOVER);
    buttons.emplace_back(font, "Display All Accounts", sf::Vector2f(bx, by + (bsize.y + gap) * 1), bsize, ACCENT, ACCENT_HOVER);
    buttons.emplace_back(font, "Update Account", sf::Vector2f(bx, by + (bsize.y + gap) * 2), bsize, ACCENT, ACCENT_HOVER);
    buttons.emplace_back(font, "Delete Account", sf::Vector2f(bx, by + (bsize.y + gap) * 3), bsize, ACCENT, ACCENT_HOVER);
    buttons.emplace_back(font, "Deposit Money", sf::Vector2f(bx, by + (bsize.y + gap) * 4), bsize, ACCENT, ACCENT_HOVER);
    buttons.emplace_back(font, "Withdraw Money", sf::Vector2f(bx, by + (bsize.y + gap) * 5), bsize, ACCENT, ACCENT_HOVER);
    buttons.emplace_back(font, "Search Account", sf::Vector2f(bx, by + (bsize.y + gap) * 6), bsize, ACCENT, ACCENT_HOVER);
    buttons.emplace_back(font, "Save and Exit", sf::Vector2f(bx, by + (bsize.y + gap) * 7), bsize, sf::Color(200, 60, 60), sf::Color(230, 80, 80));

    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                shouldExit = true;
                window.close();
                return;
            }
            if (event.type == sf::Event::MouseMoved) {
                for (auto& b : buttons) b.updateHover(mousePos);
            }
            if (event.type == sf::Event::MouseButtonPressed) {
                if (buttons[0].isClicked(mousePos, event.mouseButton)) { currentScreen = Screen::CreateAccount; return; }
                if (buttons[1].isClicked(mousePos, event.mouseButton)) { currentScreen = Screen::DisplayAccounts; return; }
                if (buttons[2].isClicked(mousePos, event.mouseButton)) { currentScreen = Screen::UpdateAccount; return; }
                if (buttons[3].isClicked(mousePos, event.mouseButton)) { currentScreen = Screen::DeleteAccount; return; }
                if (buttons[4].isClicked(mousePos, event.mouseButton)) { currentScreen = Screen::Deposit; return; }
                if (buttons[5].isClicked(mousePos, event.mouseButton)) { currentScreen = Screen::Withdraw; return; }
                if (buttons[6].isClicked(mousePos, event.mouseButton)) { currentScreen = Screen::Search; return; }
                if (buttons[7].isClicked(mousePos, event.mouseButton)) {
                    saveToFile();
                    shouldExit = true;
                    window.close();
                    return;
                }
            }
        }

        window.clear(BG_COLOR);

        // Decorative side bar
        sf::RectangleShape sideBar(sf::Vector2f(12.f, window.getSize().y - 80.f));
        sideBar.setPosition(window.getSize().x - 80.f, 40.f);
        sideBar.setFillColor(ACCENT);
        window.draw(sideBar);

        window.draw(titleBar);
        window.draw(title);
        window.draw(menuPanel);
        for (auto& b : buttons) b.draw(window);

        window.display();
    }
}

// ------------- CREATE ACCOUNT -------------

void runCreateAccount(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen) {
    sf::RectangleShape panel(sf::Vector2f(800.f, 520.f));
    panel.setPosition(240.f, 100.f);
    panel.setFillColor(PANEL_COLOR);
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(ACCENT);

    sf::Text heading;
    heading.setFont(font);
    heading.setString("Create New Account");
    heading.setCharacterSize(30);
    heading.setFillColor(sf::Color::White);
    sf::FloatRect hB = heading.getLocalBounds();
    heading.setPosition(
        panel.getPosition().x + (panel.getSize().x - hB.width) / 2.f - hB.left,
        panel.getPosition().y + 20.f
    );

    std::vector<sf::Text> labels;
    std::vector<TextBox> inputs;

    auto makeLabel = [&](const std::string& s, float x, float y) {
        sf::Text t;
        t.setFont(font);
        t.setString(s);
        t.setCharacterSize(18);
        t.setFillColor(sf::Color(220, 220, 220));
        t.setPosition(x, y);
        labels.push_back(t);
        };

    float startX = panel.getPosition().x + 40.f;
    float startY = panel.getPosition().y + 80.f;
    float rowH = 60.f;
    sf::Vector2f tbSize(450.f, 34.f);

    makeLabel("Full Name:", startX, startY);
    inputs.emplace_back(font, sf::Vector2f(startX + 200.f, startY), tbSize);

    makeLabel("Address:", startX, startY + rowH);
    inputs.emplace_back(font, sf::Vector2f(startX + 200.f, startY + rowH), tbSize);

    makeLabel("Phone (10 digits):", startX, startY + rowH * 2);
    inputs.emplace_back(font, sf::Vector2f(startX + 200.f, startY + rowH * 2), tbSize);
    inputs.back().setNumericOnly(true);

    makeLabel("Email:", startX, startY + rowH * 3);
    inputs.emplace_back(font, sf::Vector2f(startX + 200.f, startY + rowH * 3), tbSize);

    makeLabel("Type (Savings/Current):", startX, startY + rowH * 4);
    inputs.emplace_back(font, sf::Vector2f(startX + 200.f, startY + rowH * 4), tbSize);

    makeLabel("Initial Balance:", startX, startY + rowH * 5);
    inputs.emplace_back(font, sf::Vector2f(startX + 200.f, startY + rowH * 5), tbSize);
    inputs.back().setNumericOnly(true);

    Button btnBack(font, "Back", sf::Vector2f(panel.getPosition().x + 40.f,
        panel.getPosition().y + panel.getSize().y - 70.f),
        sf::Vector2f(120.f, 40.f), sf::Color(80, 80, 80), sf::Color(100, 100, 100));

    Button btnCreate(font, "Create", sf::Vector2f(panel.getPosition().x + panel.getSize().x - 180.f,
        panel.getPosition().y + panel.getSize().y - 70.f),
        sf::Vector2f(140.f, 40.f), ACCENT, ACCENT_HOVER);

    sf::Text status;
    status.setFont(font);
    status.setCharacterSize(18);
    status.setFillColor(sf::Color(255, 120, 120));
    status.setPosition(panel.getPosition().x + 40.f, panel.getPosition().y + panel.getSize().y - 110.f);

    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) { window.close(); return; }

            if (event.type == sf::Event::MouseButtonPressed) {
                for (auto& tb : inputs) tb.handleClick(mousePos);
                if (btnBack.isClicked(mousePos, event.mouseButton)) {
                    currentScreen = Screen::MainMenu;
                    return;
                }
                if (btnCreate.isClicked(mousePos, event.mouseButton)) {
                    if (accountCount >= 1000) { status.setString("Maximum account limit reached!"); continue; }

                    string fullName = inputs[0].getString();
                    string addr = inputs[1].getString();
                    string phone = inputs[2].getString();
                    string email = inputs[3].getString();
                    string type = inputs[4].getString();
                    string balStr = inputs[5].getString();

                    if (fullName.empty() || addr.empty() || phone.empty() ||
                        email.empty() || type.empty() || balStr.empty()) {
                        status.setString("All fields are required.");
                        status.setFillColor(sf::Color(255, 120, 120));
                        continue;
                    }

                    bool validName = true;
                    for (char c : fullName) {
                        if (!Alpha(c) && c != ' ') { validName = false; break; }
                    }
                    if (!validName) { status.setString("Name: only letters & spaces."); continue; }
                    if (!ValidPhone(phone)) { status.setString("Invalid phone number."); continue; }
                    if (!ValidEmail(email)) { status.setString("Invalid email format."); continue; }

                    double bal = 0.0;
                    try { bal = stod(balStr); }
                    catch (...) { status.setString("Invalid balance."); continue; }
                    if (bal < 0) { status.setString("Balance cannot be negative."); continue; }

                    if (accountCount == 0)
                        accountNumbers[accountCount] = "ACC1001";
                    else {
                        string last = accountNumbers[accountCount - 1];
                        string numStr = last.substr(3);
                        int num = stoi(numStr) + 1;
                        accountNumbers[accountCount] = "ACC" + to_string(num);
                    }

                    fullNames[accountCount] = UppCase(fullName);
                    addresses[accountCount] = addr;
                    phones[accountCount] = phone;
                    emails[accountCount] = email;
                    accountTypes[accountCount] = UppCase(type);
                    balances[accountCount] = bal;
                    accountCount++;

                    status.setFillColor(sf::Color(120, 255, 120));
                    status.setString("Account created successfully.");
                    for (auto& tb : inputs) tb.setString("");
                }
            }
            if (event.type == sf::Event::MouseMoved) {
                btnBack.updateHover(mousePos);
                btnCreate.updateHover(mousePos);
            }
            if (event.type == sf::Event::TextEntered) {
                // SFML 2.6 TextEntered event is used for text fields. [web:41][web:51]
                for (auto& tb : inputs) tb.handleText(event.text.unicode);
            }
        }

        window.clear(BG_COLOR);
        window.draw(panel);
        window.draw(heading);
        for (auto& l : labels) window.draw(l);
        for (auto& tb : inputs) tb.draw(window);
        btnBack.draw(window);
        btnCreate.draw(window);
        window.draw(status);
        window.display();
    }
}

// ------------- DISPLAY ACCOUNTS -------------

void runDisplayAccounts(sf::RenderWindow& window, sf::Font& font, Screen& currentScreen) {
    sf::RectangleShape panel(sf::Vector2f(1000.f, 520.f));
    panel.setPosition(140.f, 100.f);
    panel.setFillColor(PANEL_COLOR);
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(ACCENT);

    Button btnBack(font, "Back", sf::Vector2f(panel.getPosition().x + 20.f,
        panel.getPosition().y + 20.f),
        sf::Vector2f(100.f, 36.f),
        sf::Color(80, 80, 80), sf::Color(100, 100, 100));

    sf::Text heading;
    heading.setFont(font);
    heading.setString("All Accounts");
    heading.setCharacterSize(26);
    heading.setFillColor(sf::Color::White);
    heading.setPosition(panel.getPosition().x + 150.f, panel.getPosition().y + 20.f);

    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2f mousePos = window.mapPixelT