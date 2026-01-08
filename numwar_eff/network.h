#ifndef NETWORK_H
#define NETWORK_H

#define _WIN32_WINNT 0x0601
#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <winsock2.h>
#include <string>
#include <vector>
#include <iostream>
#include <cstring>
#include "core.h"
#pragma comment(lib, "ws2_32.lib")

#define SERVER_IP "49.235.183.159"
#define SERVER_PORT 9988
#define BUFFER_SIZE 1024
char opponentName[50];
extern char playerName[50];
void startNewGame(void);
extern GAME game;
inline int string_to_int(const std::string &str)
{
    return atoi(str.c_str());
}

struct GameStatePacket
{
    int playerID;
    int currentTurn;
    int kar;
    int enemy;
    int timeLeft;
    int board[9]; // 3x3 棋盘
    int selectedNation;
    char playerName[50];
};

class SimpleNetwork
{
private:
    SOCKET clientSocket;
    bool connected;
    std::string serverIP;
    int port;

    std::string recvBuffer; // 接收缓冲区（按行解析）

public:
    SimpleNetwork();
    ~SimpleNetwork();

    bool connectToServer(const std::string &ip, int port);
    bool isConnected() const;
    void disconnect();

    // 发送
    bool sendGameState(const GameStatePacket &state);
    bool sendMove(int moveType);
    bool sendSkill(int skillID);
    bool sendReady(bool ready);
    bool sendChat(const std::string &message);

    bool createRoom(const std::string &playerName);
    bool joinRoom(const std::string &roomId, const std::string &playerName);

    // 发送原始字符串（自动加 \n）
    bool sendString(const std::string &str);

    // 接收一整行消息（不含 \n）
    bool receiveLine(std::string &line);

private:
    bool initWinsock();
    bool sendData(const char *data, int length);
    bool receiveData(char *buffer, int &length); // 非阻塞 recv 封装
};

SimpleNetwork network;
GameStatePacket opponentState;
GameState currentState = MAIN_MENU;

bool onlineMode = false;
char roomID[20] = "";
bool isRoomCreator = false;
bool waitingForOpponent = false;
bool selfReady = false;
bool opponentReady = false;
int opponentTimeLeft = 0; // 新增：对手剩余时间
bool needsRedraw = true;

bool gameStarted = false;
int opponentTurn = 0;
int opponentKar = 0;
int opponentEnemy = 0;

bool gameRunning = true;
bool timeUp = false;
int selectedNation = 0;
int currentTurn = 0;

int remainingTime = 0;
int totalTime = 0;
int currentSkillId = 0; // 当前选择的技能ID


//================= 实现 =================

SimpleNetwork::SimpleNetwork()
    : clientSocket(INVALID_SOCKET), connected(false)
{
    initWinsock();
}

SimpleNetwork::~SimpleNetwork()
{
    disconnect();
    WSACleanup();
}

bool SimpleNetwork::initWinsock()
{
    WSADATA wsaData;
    return (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0);
}

bool SimpleNetwork::connectToServer(const std::string &ip, int port)
{
    if (connected)
        disconnect();

    serverIP = ip;
    this->port = port;

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET)
    {
        std::cerr << "failed to create socket\n";
        return false;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(clientSocket, (sockaddr *)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        std::cerr << "failed to connect the server\n";
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
        return false;
    }

    // 设置为非阻塞
    u_long mode = 1;
    ioctlsocket(clientSocket, FIONBIO, &mode);

    connected = true;
    recvBuffer.clear();
    std::cout << "success!\n";
    return true;
}

bool SimpleNetwork::isConnected() const
{
    return connected;
}

void SimpleNetwork::disconnect()
{
    if (clientSocket != INVALID_SOCKET)
    {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }
    connected = false;
    recvBuffer.clear();
}

bool SimpleNetwork::sendData(const char *data, int length)
{
    if (!connected)
        return false;

    int sent = send(clientSocket, data, length, 0);
    if (sent == SOCKET_ERROR)
    {
        int err = WSAGetLastError();
        if (err != WSAEWOULDBLOCK)
        {
            connected = false;
        }
        return false;
    }
    return true;
}

// 非阻塞 recv：有数据 -> true, buf 填充；无数据或断开 -> false
bool SimpleNetwork::receiveData(char *buffer, int &length)
{
    if (!connected)
        return false;

    length = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
    if (length == SOCKET_ERROR)
    {
        int error = WSAGetLastError();
        if (error == WSAEWOULDBLOCK)
        {
            length = 0;
            return false; // 本次没有新数据
        }
        connected = false;
        return false;
    }

    if (length == 0)
    {
        connected = false; // 对端关闭
        return false;
    }

    buffer[length] = '\0';
    return true;
}

bool SimpleNetwork::sendString(const std::string &str)
{
    std::string msg = str;
    msg += "\n"; // 一条消息一行
    return sendData(msg.c_str(), (int)msg.length());
}

bool SimpleNetwork::receiveLine(std::string &line)
{
    if (!connected)
        return false;

    char buf[BUFFER_SIZE];
    int len;

    // 尝试读取一点数据
    if (receiveData(buf, len))
    {
        recvBuffer.append(buf, len);
    }
    else
    {
        if (recvBuffer.find('\n') == std::string::npos)
            return false;
    }

    size_t pos = recvBuffer.find('\n');
    if (pos == std::string::npos)
        return false;

    line = recvBuffer.substr(0, pos);
    recvBuffer.erase(0, pos + 1);
    return true;
}

bool SimpleNetwork::sendGameState(const GameStatePacket &state)
{
    if (!connected)
        return false;

    std::string msg = "GAME_STATE|";
    char buffer[512];
    sprintf(buffer, "%d|%d|%d|%d|%d|%s|",
            state.currentTurn, state.kar, state.enemy,
            state.timeLeft, state.selectedNation, state.playerName);
    msg += buffer;

    for (int i = 0; i < 9; ++i)
    {
        msg += std::to_string(state.board[i]);
        if (i < 8)
            msg += "|";
    }
    return sendString(msg);
}

bool SimpleNetwork::createRoom(const std::string &playerName)
{
    if (!connected)
        return false;
    return sendString("CREATE_ROOM|" + playerName);
}

bool SimpleNetwork::joinRoom(const std::string &roomId, const std::string &playerName)
{
    if (!connected)
        return false;
    return sendString("JOIN_ROOM|" + roomId + "|" + playerName);
}

bool SimpleNetwork::sendReady(bool ready)
{
    if (!connected)
        return false;
    return sendString(std::string("READY|") + (ready ? "1" : "0"));
}

bool SimpleNetwork::sendMove(int moveType)
{
    if (!connected)
        return false;
    return sendString("MOVE|" + std::to_string(moveType));
}

bool SimpleNetwork::sendSkill(int skillID)
{
    if (!connected)
        return false;
    return sendString("SKILL|" + std::to_string(skillID));
}

bool SimpleNetwork::sendChat(const std::string &message)
{
    if (!connected)
        return false;
    return sendString("CHAT|" + message);
}

bool parseGameStateString(const std::string &data, GameStatePacket &state)
{
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string temp = data;
    while ((pos = temp.find('|')) != std::string::npos)
    {
        tokens.push_back(temp.substr(0, pos));
        temp.erase(0, pos + 1);
    }
    tokens.push_back(temp);

    if (tokens.size() < 15)
        return false; // 5 + 1 + 9

    state.currentTurn = string_to_int(tokens[0]);
    state.kar = string_to_int(tokens[1]);
    state.enemy = string_to_int(tokens[2]);
    state.timeLeft = string_to_int(tokens[3]);
    state.selectedNation = string_to_int(tokens[4]);

    strncpy(state.playerName, tokens[5].c_str(), 49);
    state.playerName[49] = '\0';

    for (int i = 0; i < 9; ++i)
        state.board[i] = string_to_int(tokens[6 + i]);

    return true;
}


bool connectToGameServer()
{
    if (strlen(playerName) == 0)
        strcpy(playerName, "Player");

    if (!network.connectToServer(SERVER_IP, SERVER_PORT))
    {
        std::cout << "failed to connect the server\n";
        return false;
    }
    std::cout << "success!\n";
    return true;
}

// 创建房间
void createRoom()
{
    roomID[0] = '\0';
    selfReady = opponentReady = false;
    waitingForOpponent = true;
    isRoomCreator = true;

    if (connectToGameServer())
    {
        network.createRoom(playerName);
        onlineMode = true;
        currentState = ONLINE_LOBBY;
        needsRedraw = true;
    }
}

// 加入房间
void joinRoom(const char *roomId)
{
    strncpy(roomID, roomId, 19);
    roomID[19] = '\0';
    selfReady = opponentReady = false;
    waitingForOpponent = false;
    isRoomCreator = false;

    if (connectToGameServer())
    {
        network.joinRoom(roomID, playerName);
        onlineMode = true;
        currentState = ONLINE_LOBBY;
        needsRedraw = true;
    }
}

// 每帧调用：处理服务器发来的所有消息
void handleNetworkCommunication()
{
    if (!onlineMode || !network.isConnected())
        return;

    std::string response;
    while (network.receiveLine(response))
    {
        if (response.empty())
            continue;

        size_t pos = response.find('|');
        std::string msgType = (pos != std::string::npos) ? response.substr(0, pos) : response;
        std::string data = (pos != std::string::npos) ? response.substr(pos + 1) : "";

        if (msgType == "ROOM_CREATED")
        {
            strncpy(roomID, data.c_str(), 19);
            roomID[19] = '\0';
            waitingForOpponent = true;
            needsRedraw = true;
        }
        else if (msgType == "PLAYER_JOINED")
        {
            waitingForOpponent = false;
            needsRedraw = true;
        }
        else if (msgType == "PLAYER_READY")
        {
            opponentReady = true;
            needsRedraw = true;
        }
        else if (msgType == "OPPONENT_STATE")
        {
            GameStatePacket op;
            if (parseGameStateString(data, op))
            {
                opponentState = op;
                opponentTurn = op.currentTurn;
                opponentKar = op.kar;
                opponentTimeLeft = op.timeLeft;
                needsRedraw = true;
            }
        }
        else if (msgType == "OPPONENT_DISCONNECTED")
        {
            waitingForOpponent = true;
            opponentReady = false;
            needsRedraw = true;
        }
        else if (msgType == "JOIN_FAILED")
        {
            onlineMode = false;
            currentState = ONLINE_MENU;
            needsRedraw = true;
        }
        else if (msgType == "OPPONENT_GAME_OVER")
        {
            if (currentState == IN_GAME)
            {
                if (data == "WIN")
                {
                    currentState = GAME_OVER;
                }
                else if (data == "LOSE")
                {
                    currentState = INPUT_PLAYER_NAME; 
                }
                needsRedraw = true;
            }
        }
        else if (msgType == "OPPONENT_SKILL_WEAKEN_KAR")
        {
            shakeWindow(10, 12, 12);
            game.kar -= 2;
            needsRedraw = true;
        }
        else if (msgType == "OPPONENT_SKILL_STRENGTHEN_ENEMY")
        {
            shakeWindow(10, 12, 12);
            addTime(-15); 
            needsRedraw = true;
        }

        /*
        else if (msgType == "HOST_NATION")
        {
            int n = atoi(data.c_str());
            hostNation = n;
            // 客人可以根据需要显示“房主选择了 XX 国家”
            needsRedraw = true;
        }
        */

        else if (msgType == "START_GAME")
        {
            int hostN = 0, e = 0;
            size_t p = data.find('|');
            if (p != std::string::npos)
            {
                hostN = atoi(data.substr(0, p).c_str());
                e = atoi(data.substr(p + 1).c_str());
            }

            if (e <= 0)
                e = 10;

            targetEnemy = e;

            if (isRoomCreator)
            {
                if (hostNation <= 0)
                    hostNation = (hostN > 0 ? hostN : 1);
                selectedNation = hostNation;
            }
            else
            {
                if (guestNation <= 0)
                    guestNation = 1; // 兜底
                selectedNation = guestNation;
            }

            startNewGame();
            currentState = IN_GAME;
            needsRedraw = true;
        }
    }
    if (selfReady && opponentReady && currentState == ONLINE_LOBBY)
    {
        currentState = ONLINE_CHOOSE_NATION;
        selectedNation = 0;
        needsRedraw = true;
    }
}

void sendGameData()
{
    if (!onlineMode || !network.isConnected())
        return;

    GameStatePacket state;
    state.playerID = 0;
    state.currentTurn = currentTurn;
    state.kar = game.kar;
    state.enemy = game.enemy;
    state.timeLeft = getTimeLeft();
    state.selectedNation = selectedNation;
    network.sendGameState(state);
}

#endif // NETWORK_H
