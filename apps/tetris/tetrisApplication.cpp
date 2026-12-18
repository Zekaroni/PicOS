#include "./include/GameController.h"
#include "system/SystemAPI.h"

#if defined(_WIN32)
    #define GAME_EXPORT __declspec(dllexport)
#elif defined(__linux__) || defined(__APPLE__)
    #define GAME_EXPORT __attribute__((visibility("default")))
#else
    #define GAME_EXPORT
#endif

enum UI_ELEMENTS {
    cells,

};

const int blockSize; 
inline const uint8_t pieceColors[8] = 
{ // NOTE: Idek if this will work because I use 3R3G2B (Nah prolly not)
    0,// EMPTY
    158,// I
    29,// O
    85,// T
    198,// S
    36,// Z
    132,// J
    39// L
};
inline const uint8_t uiColors[5] = 
{

};
GameController engine;

extern "C" 
{
    GAME_EXPORT void application_init(SystemAPI* api) 
    {
        const int blockSize = 24; 

    }

    GAME_EXPORT void application_update(SystemAPI* api) 
    {
        GameInput currentInput;
        currentInput.left      = api->input->isPressed(Button::LEFT  );
        currentInput.right     = api->input->isPressed(Button::RIGHT );
        currentInput.down      = api->input->isPressed(Button::DOWN  );
        currentInput.hardDrop  = api->input->isPressed(Button::UP    );
        currentInput.rotateCW  = api->input->isPressed(Button::B     );
        currentInput.rotateCCW = api->input->isPressed(Button::A     );
        currentInput.rotate180 = api->input->isPressed(Button::X     );
        currentInput.hold      = api->input->isPressed(Button::R     );
        currentInput.reset     = api->input->isPressed(Button::SELECT);
        
        // f**k, I don't have a dt right now
        engine.update(GetFrameTime(), currentInput);
        GameLogic& game = engine.getGameState();


        // TODO: Fix render methods however they need to be eventually
        // api->render->swapBuffers(); 
        api->render->clear();

        int boardOffsetX = 100; 
        api->render->drawRectangle(boardOffsetX, 0, 10 * blockSize, 20 * blockSize, colors[0]);
        for (int y = 2; y < 22; y++) 
        {
            for (int x = 0; x < 10; x++) 
            {
                uint8_t cell = game.getCell(x, y);
                if (cell > 0) 
                {
                    DrawRectangle(boardOffsetX + (x * blockSize), (y - 2) * blockSize, blockSize - 1, blockSize - 1, colors[cell]);
                }
            }
        }

        Piece current = game.getCurrentPiece();
        uint16_t shape = CONSTANTS::PIECES[current.pieceIndex][current.rotation];
        int8_t ghostY = game.getGhostY();
        for (int row = 0; row < 4; ++row) 
        {
            for (int col = 0; col < 4; ++col) 
            {
                if ((shape & (1 << (15 - (row * 4 + col)))) && (ghostY + row >= 2)) 
                {
                    int drawX = boardOffsetX + ((current.x + col) * blockSize);
                    int drawY = ((ghostY + row) - 2) * blockSize;
                    DrawRectangleLines(drawX, drawY, blockSize, blockSize, colors[current.pieceIndex + 1]); 
                }
            }
        }

        // Draw Active Piece
        for (int row = 0; row < 4; ++row) 
        {
            for (int col = 0; col < 4; ++col) 
            {
                if ((shape & (1 << (15 - (row * 4 + col)))) && (current.y + row >= 2)) 
                {
                    int drawX = boardOffsetX + ((current.x + col) * blockSize);
                    int drawY = ((current.y + row) - 2) * blockSize;
                    DrawRectangle(drawX, drawY, blockSize - 1, blockSize - 1, colors[current.pieceIndex + 1]); 
                }
            }
        }

        int uiBlockSize = 14; 
        int uiOffsetX = boardOffsetX + (10 * blockSize) + 16; 
        int uiOffsetY = 60;

        DrawText("NEXT", uiOffsetX, uiOffsetY - 30, 20, RAYWHITE);
        uint8_t nextQueue[5];
        game.getNextQueue(nextQueue, 5);

        for (int i = 0; i < 5; i++) 
        {
            uint8_t nextPieceIndex = nextQueue[i];
            uint16_t nextShape = CONSTANTS::PIECES[nextPieceIndex][0]; 

            for (int row = 0; row < 4; ++row) 
            {
                for (int col = 0; col < 4; ++col) 
                {
                    if (nextShape & (1 << (15 - (row * 4 + col)))) 
                    {
                        int drawX = uiOffsetX + (col * uiBlockSize);
                        int drawY = uiOffsetY + (i * 5 * uiBlockSize) + (row * uiBlockSize); 
                        
                        DrawRectangle(drawX, drawY, uiBlockSize - 1, uiBlockSize - 1, colors[nextPieceIndex + 1]);
                    }
                }
            }
        }

        int uiHoldOffsetX = 16;
        int uiHoldOffsetY = 20; 

        DrawText("HOLD", uiHoldOffsetX, uiHoldOffsetY, 20, game.canHoldPiece() ? RAYWHITE : GRAY);

        if (game.hasHeldPiece()) 
        {
            uint8_t holdIndex = game.getHeldPieceIndex();
            uint16_t holdShape = CONSTANTS::PIECES[holdIndex][0]; 

            for (int row = 0; row < 4; ++row) 
            {
                for (int col = 0; col < 4; ++col) 
                {
                    if (holdShape & (1 << (15 - (row * 4 + col)))) 
                    {
                        int drawX = uiHoldOffsetX + (col * uiBlockSize);
                        int drawY = (uiHoldOffsetY + uiBlockSize * 2) + (row * uiBlockSize); 
                        
                        Color pieceColor = colors[holdIndex + 1];
                        
                        if (!game.canHoldPiece()) 
                        {
                            pieceColor.r /= 2; 
                            pieceColor.g /= 2; 
                            pieceColor.b /= 2;
                        }

                        DrawRectangle(drawX, drawY, uiBlockSize - 1, uiBlockSize - 1, pieceColor);
                    }
                }
            }
        }
    }
}