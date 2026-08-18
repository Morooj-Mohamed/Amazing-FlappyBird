#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include<SFML/Window.hpp>
#include<SFML/System.hpp>
#include <iostream>
#include <vector>
#include<cmath>
#include <ctime>
#include <istream>
#include <ostream>
#include <fstream>

using namespace std;
using namespace sf;
int windowWidth = 900;
int windowlength = 504;
float leftmost_WindowBoundary = -90.f;
int currenttokenindex = 0;
Texture slowtexture;
Texture shieldtexture;
const int menu_number = 5;
const int levels_number = 4;    //م ثوابت في الكود كله
const int settings_number = 2;
const int y = 425;
bool gameOver = false;
float volume = 50;
enum GameState { MENU, LEVELS, SETTINGS, ABOUT, PLAYING }; //بتحدد الحاله انا في اني شاشه دلوقتي
GameState state = MENU;
Text menu_txt[menu_number];
string menustring[menu_number] = { "Flappy Bird","Levels","settings","About","Exit" };
Text levels_txt[levels_number];
string levelstrings[levels_number] = { "Beginner","Intermediate","Advanced","Back" };
Text settings_txt[settings_number];
string settingstrings[settings_number] = { "Sound","Back" };
Text abouttext, aboutback;
Font Aboutfont;
bool gravity;
struct GUI {
    Sprite sprite;
    Texture texture;
} bird, background1, base1, base2, secbase1, secbase2, background2, tap1, background3, soundPic, speaker, muted, bluetoken, purpletoken;

struct Bird {
    Sprite sprite;       // for any moving or animation use it.
    Texture textures[10]; // max it according each frame in each level
    int num_frame;
    float y;
    float gravity = 600.0f;
    float velocity_y;
    float counter = 0;   //icreament frame.
    int texture_swaping;    //what photo appear.
    bool InGround = false;
    bool playingStarted = false;   //if we use the space to start

    SoundBuffer flyingbuffer;   //sound of flying(wing sound)
    Sound flyingsound;
    SoundBuffer specialbuffer;
    Sound specialsound;
    SoundBuffer hitBuffer;
    Sound hitSound;
    SoundBuffer token_activatedBuffer;
    Sound token_activated;
    SoundBuffer token_deactivatedBuffer;
    Sound token_deactivated;
    SoundBuffer pointBuffer;
    Sound pointSound;
    //shield
    bool shield = false;
    Clock shieldClock;
    //slow
    bool slow = false;
    Clock slowClock;
    float deltaTime;
    int jumpcount = 0;
    float height;
    float width;
};


struct pipe_group
{
    Sprite pipe_sprite[2];
    bool scored = false;
};

struct pipes
{
    int up_min_y = 65;
    int up_max_y = 127;
    int down_min_y = 327;
    int down_max_y = 252;
    float rand_x = 200 + rand() % (400 - 200 + 1);
    float up_rand_y = 0.f;
    float down_rand_y = 0.f;
    float movement = 0.f;
    Vector2f distance_moved = Vector2f(0.f, 0.f); ;
    Vector2f spawn_distance;
    Vector2f velocity;
    Vector2f scale_down;
    Vector2f scale_up;
    Texture pipe_texture;
}pipe_easy, pipe_intermediate, pipe_advanced;
vector < pipe_group> easy_pair, intermediate_pair, advanced_pair;

float token_delay = 2.0f;
enum  tokentype { slow_token, shield_token };
enum token_delay_level { easy, intermediate, advanced };
token_delay_level level;
struct token {
    Sprite sprite;
    tokentype type;
    float speed;    //function for every level speed
    Vector2f scale_shield = Vector2f(0.005f, 0.005f);
    Vector2f scale_slow = Vector2f(0.005f, 0.005f);
    Vector2f pos = Vector2f(0, 0);    //when using the values pos.x and pos.y
    int y_up_limit = 45;
    int y_down_limit = 348;
    int x_right_limit = 0;
    int x_left_limit = 350;
    bool slowed_pipes = false;
    Clock slowedTimer;
} tokens[4];

void Birdframe(Bird& bird, int Level) {

    if (Level == 1) {
        level = easy;
        bird.num_frame = 3;
        bird.textures[0].loadFromFile("TAFB Assets/b0.png");
        bird.textures[1].loadFromFile("TAFB Assets/b1.png");
        bird.textures[2].loadFromFile("TAFB Assets/b2.png");
        bird.sprite.setScale(1.0f, 1.0f);

        if (!bird.flyingbuffer.loadFromFile("TAFB Assets/Flappy Bird_sounds_sfx_wing.wav")) {
            cout << "Error!! The file doesnot upload." << endl;
        }

        else {
            bird.flyingsound.setBuffer(bird.flyingbuffer);
            bird.flyingsound.setVolume(volume);
        }

        if (!bird.specialbuffer.loadFromFile("TAFB Assets/hendi.wav")) {
            cout << "Error ! Henedi Sound Not Found" << endl;
        }
        else {
            bird.specialsound.setBuffer(bird.specialbuffer);
            bird.specialsound.setVolume(volume);
        }
        if (!bird.hitBuffer.loadFromFile("TAFB Assets/sfx_hit.wav")) {
            cout << "Error loading hit sound" << endl;
        }
        else {
            bird.hitSound.setBuffer(bird.hitBuffer);
            bird.hitSound.setVolume(volume);
        }
        if (!bird.token_activatedBuffer.loadFromFile("TAFB Assets/activated.wav")) {
            cout << "Error loading activated sound" << endl;
        }
        else {
            bird.token_activated.setBuffer(bird.token_activatedBuffer);
            bird.token_activated.setVolume(volume);
        }
        if (!bird.token_deactivatedBuffer.loadFromFile("TAFB Assets/deactivated.wav")) {
            cout << "Error loading deactivated sound" << endl;
        }
        else {
            bird.token_deactivated.setBuffer(bird.token_deactivatedBuffer);
            bird.token_deactivated.setVolume(volume);
        }
        if (!bird.pointBuffer.loadFromFile("TAFB Assets/point.wav")) {
            cout << "Error loading point sound" << endl;
        }
        else {
            bird.pointSound.setBuffer(bird.pointBuffer);
            bird.pointSound.setVolume(volume);
        }
    }

    if (Level == 2) {
        level = intermediate;
        bird.num_frame = 4;
        bird.textures[0].loadFromFile("TAFB Assets/b2f0.png");
        bird.textures[1].loadFromFile("TAFB Assets/b2f1.png");
        bird.textures[2].loadFromFile("TAFB Assets/b2f2.png");
        bird.textures[3].loadFromFile("TAFB Assets/b2f3.png");
        bird.sprite.setScale(0.22f, 0.22f);
        if (!bird.flyingbuffer.loadFromFile("TAFB Assets/Flappy Bird_sounds_sfx_wing.wav")) {
            cout << "Error!! The file doesnot upload." << endl;

        }
        else {
            bird.flyingsound.setBuffer(bird.flyingbuffer);
            bird.flyingsound.setLoop(false);
            bird.flyingsound.setVolume(volume);
            bird.flyingsound.stop();
        }
        if (!bird.specialbuffer.loadFromFile("TAFB Assets/pingu.wav")) {
            cout << "Error ! pingu Sound Not Found" << endl;
        }

        else {
            bird.specialsound.setBuffer(bird.specialbuffer);
            bird.specialsound.setVolume(volume); //  عالي شوية عشان يبان
        }
        if (!bird.hitBuffer.loadFromFile("TAFB Assets/sfx_hit.wav")) {
            cout << "Error loading hit sound" << endl;
        }
        else {
            bird.hitSound.setBuffer(bird.hitBuffer);
            bird.hitSound.setVolume(volume);
        }

        if (!bird.token_activatedBuffer.loadFromFile("TAFB Assets/activated.wav")) {
            cout << "Error loading activated sound" << endl;
        }
        else {
            bird.token_activated.setBuffer(bird.token_activatedBuffer);
            bird.token_activated.setVolume(volume);
        }
        if (!bird.token_deactivatedBuffer.loadFromFile("TAFB Assets/deactivated.wav")) {
            cout << "Error loading deactivated sound" << endl;
        }
        else {
            bird.token_deactivated.setBuffer(bird.token_deactivatedBuffer);
            bird.token_deactivated.setVolume(volume);
        }
        if (!bird.pointBuffer.loadFromFile("TAFB Assets/point.wav")) {
            cout << "Error loading point sound" << endl;
        }
        else {
            bird.pointSound.setBuffer(bird.pointBuffer);
            bird.pointSound.setVolume(volume);
        }
    }

    if (Level == 3) {
        level = advanced;
        bird.num_frame = 5;
        bird.textures[0].loadFromFile("TAFB Assets/birdlev0.png");
        bird.textures[1].loadFromFile("TAFB Assets/birdlev1.png");
        bird.textures[2].loadFromFile("TAFB Assets/birdlev2.png");
        bird.textures[3].loadFromFile("TAFB Assets/birdlev3.png");
        bird.textures[4].loadFromFile("TAFB Assets/birdlev4.png");
        bird.sprite.setScale(0.07f, 0.07f);
        if (!bird.flyingbuffer.loadFromFile("TAFB Assets/Flappy Bird_sounds_sfx_wing.wav")) {
            cout << "Error!! The file doesnot upload." << endl;
        }
        else {
            bird.flyingsound.setBuffer(bird.flyingbuffer);
            bird.flyingsound.setVolume(volume);
            bird.flyingsound.setLoop(false);
            bird.flyingsound.stop();
        }
        if (!bird.hitBuffer.loadFromFile("TAFB Assets/sfx_hit.wav")) {
            cout << "Error loading hit sound" << endl;
        }
        else {
            bird.hitSound.setBuffer(bird.hitBuffer);
            bird.hitSound.setVolume(volume);
        }
        if (!bird.token_activatedBuffer.loadFromFile("TAFB Assets/activated.wav")) {
            cout << "Error loading activated sound" << endl;
        }
        else {
            bird.token_activated.setBuffer(bird.token_activatedBuffer);
            bird.token_activated.setVolume(volume);
        }
        if (!bird.token_deactivatedBuffer.loadFromFile("TAFB Assets/deactivated.wav")) {
            cout << "Error loading deactivated sound" << endl;
        }
        else {
            bird.token_deactivated.setBuffer(bird.token_deactivatedBuffer);
            bird.token_deactivated.setVolume(volume);
        }
        if (!bird.pointBuffer.loadFromFile("TAFB Assets/point.wav")) {
            cout << "Error loading point sound" << endl;
        }
        else {
            bird.pointSound.setBuffer(bird.pointBuffer);
            bird.pointSound.setVolume(volume);
        }
    } bird.sprite.setTexture(bird.textures[0], true);

    FloatRect bounders = bird.sprite.getLocalBounds();
    bird.width = bounders.width;
    bird.height = bounders.height;
    bird.sprite.setOrigin(bird.width / 2.0f, bird.height / 2.0f);
    bird.sprite.setPosition(100, 220);
    bird.y = 320;
    bird.jumpcount = 0;
    bird.velocity_y = 0;
    bird.texture_swaping = 0;
    bird.playingStarted = false; // when we start a new level return again
}

void Updating(Bird& bird, float dt, int Level) {
    if (bird.playingStarted && gravity) {
        bird.velocity_y += bird.gravity * dt;
        bird.sprite.move(0, bird.velocity_y * dt);

       if (bird.sprite.getPosition().y > 450) {
            if (level != advanced)
            {
                bird.sprite.setPosition(100, 450);
                bird.velocity_y = 0;
            }
        }
        if (bird.sprite.getPosition().y < 0) {
            bird.sprite.setPosition(100, 0);
            bird.velocity_y = 0;
        }

        if (bird.velocity_y < 0) {
            bird.sprite.setRotation(-20.0f);
        }
        else {
            float desiredRotation = bird.velocity_y * 0.1f;
            if (desiredRotation > 40.0f) {
                desiredRotation = 40.0f;
            }
            bird.sprite.setRotation(desiredRotation);

        }
    }
    else {
        bird.sprite.setPosition(100, 220);
        bird.sprite.setRotation(0);
        bird.velocity_y = 0;
    }
    if (!bird.InGround) {
        bird.counter += dt;
        if (bird.counter >= 0.10f) { // change the frame texture index when comes 0.10sec.
            bird.texture_swaping++;
            if (bird.texture_swaping >= bird.num_frame) {
                bird.texture_swaping = 0; // start counting again
            }
            bird.sprite.setTexture(bird.textures[bird.texture_swaping], true);
            bird.counter = 0;   //to start a new from zero again &again
        }
    }


    else {

        if (Level == 3) {
            bird.sprite.setTexture(bird.textures[4], true);
        }
        else {
            bird.sprite.setTexture(bird.textures[0], true);
            bird.sprite.setPosition(bird.sprite.getPosition().x, 450);
        }
        bird.sprite.setRotation(20.0f); // when it falls & standing in the ground with angle 20
    }
}

void Birdsound(Bird& bird, int currentLevel) {
    bird.velocity_y = -250;
    bird.flyingsound.play();
    bird.jumpcount++;
    if (currentLevel == 1) {
        if (bird.jumpcount >= 15) {
            bird.specialsound.play();
            bird.jumpcount = 0; // ارجع عد من الأول
        }

    }
    if (currentLevel == 2) {
        if (bird.jumpcount >= 15) {
            bird.specialsound.play();
            bird.jumpcount = 0; // ارجع عد من الأول
        }

    }
}

//easy pipe
void PipeSpawning_EasyLvl(bool tapped)
{
    if (!tapped)
        return;
    pipe_group new_easy_pipe;
    pipe_easy.up_rand_y = pipe_easy.up_min_y + rand() % (pipe_easy.up_max_y - pipe_easy.up_min_y + 1);
    pipe_easy.down_rand_y = pipe_easy.down_max_y + rand() % (pipe_easy.down_min_y - pipe_easy.down_max_y + 1);
    new_easy_pipe.pipe_sprite[0].setTexture(pipe_easy.pipe_texture);
    new_easy_pipe.pipe_sprite[0].setScale(pipe_easy.scale_down);
    new_easy_pipe.pipe_sprite[0].setPosition(1000.f, pipe_easy.down_rand_y);
    new_easy_pipe.pipe_sprite[1].setTexture(pipe_easy.pipe_texture);
    new_easy_pipe.pipe_sprite[1].setScale(pipe_easy.scale_up);
    new_easy_pipe.pipe_sprite[1].setPosition(1000.f, pipe_easy.up_rand_y);
    easy_pair.push_back(new_easy_pipe);
}

void Start_Pipe_EasyLvl(bool tapped)
{
    pipe_easy.scale_down = Vector2f(0.031f, 0.045f);
    pipe_easy.scale_up = Vector2f(0.031f, -0.045f);
    pipe_easy.velocity.x = -150;
    pipe_easy.pipe_texture;
    if (pipe_easy.pipe_texture.loadFromFile("TAFB Assets/easy-lvl-pipe.png"))
    {
        easy_pair.clear();
        PipeSpawning_EasyLvl(tapped);
    }
}
void PipeMovement_EasyLvl(Time& dt, bool tapped)
{
    pipe_easy.rand_x = 350;
    pipe_easy.spawn_distance = Vector2f(pipe_easy.rand_x, 0);
    pipe_easy.movement = pipe_easy.velocity.x * dt.asSeconds();
    pipe_easy.distance_moved += Vector2f(abs(pipe_easy.movement), 0);
    if (pipe_easy.distance_moved.x >= pipe_easy.spawn_distance.x)
    {
        PipeSpawning_EasyLvl(tapped);
        pipe_easy.distance_moved.x = 0;
        pipe_easy.up_rand_y = pipe_easy.up_min_y + rand() % (pipe_easy.up_max_y - pipe_easy.up_min_y + 1);
        pipe_easy.down_rand_y = pipe_easy.down_min_y + rand() % (pipe_easy.down_max_y - pipe_easy.down_min_y + 1);
        pipe_easy.spawn_distance = Vector2f(pipe_easy.rand_x, 0);
    }
    for (int i = 0; i < easy_pair.size(); i++)
    {
        easy_pair[i].pipe_sprite[0].move(pipe_easy.velocity.x * dt.asSeconds(), 0);
        easy_pair[i].pipe_sprite[1].move(pipe_easy.velocity.x * dt.asSeconds(), 0);
        if (easy_pair[i].pipe_sprite[0].getGlobalBounds().left < leftmost_WindowBoundary && easy_pair[i].pipe_sprite[1].
            getGlobalBounds().left < leftmost_WindowBoundary)
        {
            easy_pair.erase(easy_pair.begin() + i);
            i--;
        }
    }
}
void Draw_EasyLvl(RenderWindow& window)
{
    for (int i = 0; i < easy_pair.size(); i++)
    {
        window.draw(easy_pair[i].pipe_sprite[0]);
        window.draw(easy_pair[i].pipe_sprite[1]);
    }
    window.draw(base1.sprite);
    window.draw(base2.sprite);
}


//intermediate pipe
void PipeSpawning_IntermediateLvl(bool tapped)
{
    if (!tapped)
        return;
    pipe_group new_intermediate_pipe;
    pipe_intermediate.up_rand_y = pipe_intermediate.up_min_y + rand() % (pipe_intermediate.up_max_y - pipe_intermediate.up_min_y + 1);
    pipe_intermediate.down_rand_y = pipe_intermediate.down_max_y + rand() % (pipe_intermediate.down_min_y - pipe_intermediate.down_max_y + 1);
    new_intermediate_pipe.pipe_sprite[0].setTexture(pipe_intermediate.pipe_texture);
    new_intermediate_pipe.pipe_sprite[0].setScale(pipe_intermediate.scale_down);
    new_intermediate_pipe.pipe_sprite[0].setPosition(1000.f, pipe_intermediate.down_rand_y);
    new_intermediate_pipe.pipe_sprite[1].setTexture(pipe_intermediate.pipe_texture);
    new_intermediate_pipe.pipe_sprite[1].setScale(pipe_intermediate.scale_up);
    new_intermediate_pipe.pipe_sprite[1].setPosition(1000.f, pipe_intermediate.up_rand_y);
    intermediate_pair.push_back(new_intermediate_pipe);
}

void Start_Pipe_IntermediateLvl(bool tapped)
{
    pipe_intermediate.scale_down = Vector2f(0.044f, 0.058f);
    pipe_intermediate.scale_up = Vector2f(0.044f, -0.058f);
    pipe_intermediate.velocity.x = -250;
    pipe_intermediate.pipe_texture;
    if (pipe_intermediate.pipe_texture.loadFromFile("TAFB Assets/intermediate-lvl-pipe.png"))
    {
        intermediate_pair.clear();
        PipeSpawning_IntermediateLvl(tapped);

    }
}
void PipeMovement_IntermediateLvl(Time& dt, bool tapped)
{
    pipe_intermediate.spawn_distance = Vector2f(pipe_intermediate.rand_x, 0);
    pipe_intermediate.movement = pipe_intermediate.velocity.x * dt.asSeconds();
    pipe_intermediate.distance_moved += Vector2f(abs(pipe_intermediate.movement), 0);
    if (pipe_intermediate.distance_moved.x >= pipe_intermediate.spawn_distance.x)
    {
        PipeSpawning_IntermediateLvl(tapped);
        pipe_intermediate.distance_moved.x = 0;
        pipe_intermediate.rand_x = 200 + rand() % (450 - 200 + 1);
        pipe_intermediate.spawn_distance = Vector2f(pipe_intermediate.rand_x, 0);
    }
    for (int i = 0; i < intermediate_pair.size(); i++)
    {
        intermediate_pair[i].pipe_sprite[0].move(pipe_intermediate.velocity.x * dt.asSeconds(), 0);
        intermediate_pair[i].pipe_sprite[1].move(pipe_intermediate.velocity.x * dt.asSeconds(), 0);
        if (intermediate_pair[i].pipe_sprite[0].getGlobalBounds().left < leftmost_WindowBoundary && intermediate_pair[i].pipe_sprite[1].getGlobalBounds().left < leftmost_WindowBoundary)
        {
            intermediate_pair.erase(intermediate_pair.begin() + i);
            i--;
        }
    }
}
void Draw_IntermediateLvl(RenderWindow& window)
{
    window.draw(background2.sprite);
    for (int i = 0; i < intermediate_pair.size(); i++)
    {
        window.draw(intermediate_pair[i].pipe_sprite[0]);
        window.draw(intermediate_pair[i].pipe_sprite[1]);
    }
    window.draw(secbase1.sprite);
    window.draw(secbase2.sprite);
}

//advanced pipe
void PipeSpawning_AdvancedLvl(bool tapped)
{
    if (!tapped)
        return;
    pipe_group new_advanced_pipe;
    pipe_advanced.up_rand_y = pipe_advanced.up_min_y + rand() % (pipe_advanced.up_max_y - pipe_advanced.up_min_y + 1);
    pipe_advanced.down_rand_y = pipe_advanced.down_max_y + rand() % (pipe_advanced.down_min_y - pipe_advanced.down_max_y + 1);
    new_advanced_pipe.pipe_sprite[0].setTexture(pipe_advanced.pipe_texture);
    new_advanced_pipe.pipe_sprite[0].setScale(pipe_advanced.scale_down);
    new_advanced_pipe.pipe_sprite[0].setPosition(1000.f, pipe_advanced.down_rand_y);
    new_advanced_pipe.pipe_sprite[1].setTexture(pipe_advanced.pipe_texture);
    new_advanced_pipe.pipe_sprite[1].setScale(pipe_advanced.scale_up);
    new_advanced_pipe.pipe_sprite[1].setPosition(1000.f, pipe_advanced.up_rand_y);
    advanced_pair.push_back(new_advanced_pipe);
}

void Start_Pipe_AdvancedLvl(bool tapped)
{
    pipe_advanced.scale_down = Vector2f(0.044f, 0.049f);
    pipe_advanced.scale_up = Vector2f(0.044f, -0.049f);
    pipe_advanced.velocity.x = -310;
    pipe_advanced.pipe_texture;
    if (pipe_advanced.pipe_texture.loadFromFile("TAFB Assets/hard-lvl-pipe.png"))
    {
        advanced_pair.clear();
        PipeSpawning_AdvancedLvl(tapped);

    }
}
void PipeMovement_AdvancedLvl(Time& dt, bool tapped)
{
    pipe_advanced.spawn_distance = Vector2f(pipe_advanced.rand_x, 0);
    pipe_advanced.movement = pipe_advanced.velocity.x * dt.asSeconds();
    pipe_advanced.distance_moved += Vector2f(abs(pipe_advanced.movement), 0);
    if (pipe_advanced.distance_moved.x >= pipe_advanced.spawn_distance.x)
    {
        PipeSpawning_AdvancedLvl(tapped);
        pipe_advanced.distance_moved.x = 0;
        pipe_advanced.rand_x = 100 + rand() % (350 - 100 + 1);
        pipe_advanced.spawn_distance = Vector2f(pipe_advanced.rand_x, 0);
    }
    for (int i = 0; i < advanced_pair.size(); i++)
    {
        advanced_pair[i].pipe_sprite[0].move(pipe_advanced.velocity.x * dt.asSeconds(), 0);
        advanced_pair[i].pipe_sprite[1].move(pipe_advanced.velocity.x * dt.asSeconds(), 0);
        if (advanced_pair[i].pipe_sprite[0].getGlobalBounds().left < leftmost_WindowBoundary && advanced_pair[i].pipe_sprite[1].getGlobalBounds().left < leftmost_WindowBoundary)
        {
            advanced_pair.erase(advanced_pair.begin() + i);
            i--;
        }
    }
}
void Draw_AdvancedLvl(RenderWindow& window)
{
    window.draw(background3.sprite);
    for (int i = 0; i < advanced_pair.size(); i++)
    {
        window.draw(advanced_pair[i].pipe_sprite[0]);
        window.draw(advanced_pair[i].pipe_sprite[1]);
    }
}

void typeoftoken(token& tokens, tokentype currenttype) {
    tokens.type = currenttype;
    if (tokens.type == slow_token) {
        tokens.sprite.setTexture(slowtexture);
    }
    else {
        tokens.sprite.setTexture(shieldtexture);
    }
    tokens.sprite.setScale(0.03f, 0.03f);
    int position_x = windowWidth + 50;
    int random_y = tokens.y_up_limit + rand() % (tokens.y_down_limit - tokens.y_up_limit + 1);
    tokens.sprite.setPosition(position_x, random_y);//setting the actual position

}

void token_respawn_delay() {
    if (level == easy) {
        token_delay = 6.f;
    }
    else if (level == intermediate) {
        token_delay = 5.f;

    }
    else if (level == advanced) {
        token_delay = 4.5f;
    }
}

void tokenspeedeasy(float& deltaTime, bool tapped) {
    if (!tapped)
        return;
    for (int i = 0; i < 4; i++) {
        tokens[i].speed = pipe_easy.velocity.x;
        tokens[i].sprite.move(tokens[i].speed * deltaTime, 0);

        if (tokens[i].sprite.getPosition().x < -150) {
            int choice = rand() % 2;
            typeoftoken(tokens[i], choice == 0 ? slow_token : shield_token);
        }
    }

}

void tokenspeedintermediate(float& deltaTime, bool tapped) {
    if (!tapped)
        return;
    for (int i = 0; i < 4; i++) {
        tokens[i].speed = pipe_intermediate.velocity.x;
        tokens[i].sprite.move(tokens[i].speed * deltaTime, 0);

        if (tokens[i].sprite.getPosition().x < -150) {
            int choice = rand() % 2;
            typeoftoken(tokens[i], choice == 0 ? slow_token : shield_token);
        }
    }
}

void tokenspeedadvance(float& deltaTime, bool tapped) {
    if (!tapped)
        return;
    for (int i = 0; i < 4; i++) {
        tokens[i].speed = pipe_advanced.velocity.x;
        tokens[i].sprite.move(tokens[i].speed * deltaTime, 0);

        if (tokens[i].sprite.getPosition().x < -150) {
            int choice = rand() % 2;
            typeoftoken(tokens[i], choice == 0 ? slow_token : shield_token);
        }
    }
}

void drawtoken(int currenttokenindex, RenderWindow& window) {
    window.draw(tokens[currenttokenindex].sprite);
}

void spawningSingleToken(bool tapped) {  //one type of token at a time
    if (!tapped)
        return;
    int choice = rand() % 2;  //0=slow , 1=shield
    int index = rand() % 4;
    typeoftoken(tokens[index], choice == 0 ? slow_token : shield_token);
}

bool checkCollision(Bird& flyingbird) //Checks collision with pipes and ground in order to trigger game over.
{
    if (level == easy)
    {
        for (int i = 0; i < easy_pair.size(); i++)
        {
            if (flyingbird.sprite.getGlobalBounds().intersects(easy_pair[i].pipe_sprite[0].getGlobalBounds()) ||
                flyingbird.sprite.getGlobalBounds().intersects(easy_pair[i].pipe_sprite[1].getGlobalBounds()))
                return true;
        }
        if (flyingbird.sprite.getGlobalBounds().intersects(base1.sprite.getGlobalBounds()) ||
            flyingbird.sprite.getGlobalBounds().intersects(base2.sprite.getGlobalBounds())) {
            return true;
        }
    }
    else if (level == intermediate)
    {
        for (int i = 0; i < intermediate_pair.size(); i++)
        {
            if (flyingbird.sprite.getGlobalBounds().intersects(intermediate_pair[i].pipe_sprite[0].getGlobalBounds()) || flyingbird.sprite.getGlobalBounds().
                intersects(intermediate_pair[i].pipe_sprite[1].getGlobalBounds()))
                return true;

        }
        if (flyingbird.sprite.getGlobalBounds().intersects(secbase1.sprite.getGlobalBounds()) ||
            flyingbird.sprite.getGlobalBounds().intersects(secbase2.sprite.getGlobalBounds())) {
            return true;

        }
    }
    else if (level == advanced)
    {
        for (int i = 0; i < advanced_pair.size(); i++)
        {
            if (flyingbird.sprite.getGlobalBounds().intersects(advanced_pair[i].pipe_sprite[0].getGlobalBounds()) || flyingbird.sprite.getGlobalBounds().
                intersects(advanced_pair[i].pipe_sprite[1].getGlobalBounds()))
                return true;

        }
    }
    return false;
}

void checkCollisionwithToken(Bird& flyingbird)
{
    if (flyingbird.sprite.getGlobalBounds().intersects(tokens[currenttokenindex].sprite.getGlobalBounds())) {
        tokens[currenttokenindex].sprite.setPosition(1000, 1000);
        flyingbird.token_activated.play();
        if (tokens[currenttokenindex].type == shield_token) {
            flyingbird.shield = true;
            flyingbird.shieldClock.restart();
        }
        else if (tokens[currenttokenindex].type == slow_token)
        {
            flyingbird.slow = true;
            pipe_easy.velocity.x = pipe_easy.velocity.x * 0.65f; // 35% slower
            pipe_intermediate.velocity.x = pipe_intermediate.velocity.x * 0.5f; // 50% slower
            pipe_advanced.velocity.x = pipe_advanced.velocity.x * 0.5f; // 50% slower
            flyingbird.slowClock.restart();
        }
    }
}

void reset_speed(Bird& flyingbird) {
    if (!flyingbird.slow) {
        pipe_easy.velocity.x = -150;
        pipe_intermediate.velocity.x = -250;
        pipe_advanced.velocity.x = -310;
    }
}

void checkCollisionofTokenwithPipes() //Ensures that NO collision occurs between tokens and  pipes.
{
    if (level == easy) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < easy_pair.size(); j++) {
                if (tokens[i].sprite.getGlobalBounds().intersects(easy_pair[j].pipe_sprite[0].getGlobalBounds()) ||
                    tokens[i].sprite.getGlobalBounds().intersects(easy_pair[j].pipe_sprite[1].getGlobalBounds()))
                {
                    tokens[i].sprite.setPosition(1000, 1000);
                }
            }
        }
    }
    else if (level == intermediate)
    {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < intermediate_pair.size(); j++) {
                if (tokens[i].sprite.getGlobalBounds().intersects(intermediate_pair[j].pipe_sprite[0].getGlobalBounds()) ||
                    tokens[i].sprite.getGlobalBounds().intersects(intermediate_pair[j].pipe_sprite[1].getGlobalBounds()))
                {
                    tokens[i].sprite.setPosition(1000, 1000);
                }
            }
        }
    }

    else if (level == advanced)
    {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < advanced_pair.size(); j++) {
                if (tokens[i].sprite.getGlobalBounds().intersects(advanced_pair[j].pipe_sprite[0].getGlobalBounds()) ||
                    tokens[i].sprite.getGlobalBounds().intersects(advanced_pair[j].pipe_sprite[1].getGlobalBounds()))
                {
                    tokens[i].sprite.setPosition(1000, 1000);
                }
            }
        }
    }
}
int score = 0;
int highscore = 0;

int highscoreEasy() {
    ifstream file("highscoreEasy.txt");
    if (file.is_open()) {
        file >> highscore;
        file.close();
    }
    return highscore;
}
int highscoreInt() {
    ifstream file("highscoreInt.txt");
    if (file.is_open()) {
        file >> highscore;
        file.close();
    }
    return highscore;
}
int highscoreAdv() {
    ifstream file("highscoreAdv.txt");
    if (file.is_open()) {
        file >> highscore;
        file.close();
    }
    return highscore;
}

void highscoresaving(int score) {
    if (level == easy) {
        ofstream file("highscoreEasy.txt");
        if (file.is_open()) {
            file << score;
            file.close();
        }
    }
    else if (level == intermediate)
    {
        ofstream file("highscoreInt.txt");
        if (file.is_open()) {
            file << score;
            file.close();
        }
    }
    else if (level == advanced)
    {
        ofstream file("highscoreAdv.txt");
        if (file.is_open()) {
            file << score;
            file.close();
        }
    }
}

Text scoretex;
Text hightex;
void scoretexture(Font& a, float scale, float xposition, float yposition) {
    scoretex.setFont(a);
    scoretex.setScale(scale, scale);
    scoretex.setPosition(xposition, yposition);
    scoretex.setFillColor(Color::White);
    scoretex.setOutlineColor(Color(71, 48, 11));
    scoretex.setOutlineThickness(5);
}

void hightexture(Font& a, float scale, float xposition, float yposition) {
    hightex.setFont(a);
    hightex.setScale(scale, scale);
    hightex.setPosition(xposition, yposition);
    hightex.setFillColor(Color::White);
    hightex.setOutlineColor(Color(71, 48, 11));
    hightex.setOutlineThickness(5);
}

void gameoverText(RenderWindow& window, Font& font)
{
    Text gameovertext;
    gameovertext.setFont(font);
    gameovertext.setString("GAME   OVER");
    gameovertext.setCharacterSize(55);
    gameovertext.setFillColor(Color(250, 161, 73));
    gameovertext.setOutlineColor(Color::White);
    gameovertext.setOutlineThickness(4);
    gameovertext.setLetterSpacing(6);
    gameovertext.setPosition(300, 60);
    window.draw(gameovertext);
}

void scoreCalcEasy(Bird& flyingbird)
{
    for (int i = 0; i < easy_pair.size(); i++)
    {
        float pipeRight = easy_pair[i].pipe_sprite[0].getPosition().x;
        if (!easy_pair[i].scored &&
            pipeRight + 90 < flyingbird.sprite.getPosition().x)
        {
            score++;
            easy_pair[i].scored = true;
            flyingbird.pointSound.play();
        }
    }
}

void scoreCalcInt(Bird& flyingbird)
{
    for (int i = 0; i < intermediate_pair.size(); i++)
    {
        float pipeRight = intermediate_pair[i].pipe_sprite[0].getPosition().x;
        if (!intermediate_pair[i].scored &&
            pipeRight + 90 < flyingbird.sprite.getPosition().x)
        {
            score++;
            intermediate_pair[i].scored = true;
            flyingbird.pointSound.play();
        }
    }
}
void scoreCalcAdv(Bird& flyingbird)
{
    for (int i = 0; i < advanced_pair.size(); i++)
    {
        float pipeRight = advanced_pair[i].pipe_sprite[0].getPosition().x;
        if (!advanced_pair[i].scored &&
            pipeRight + 90 < flyingbird.sprite.getPosition().x)
        {
            score++;
            advanced_pair[i].scored = true;
            flyingbird.pointSound.play();
        }
    }
}


void GameOverMenu(RenderWindow& window, Font& font)
{
    Texture goTexture;
    Sprite goSprite;
    Text clickletterR;
    Text clickletterM;
    clickletterR.setFont(font);
    clickletterR.setString("Press    R    to   retry");
    clickletterR.setScale(0.55, 0.55);
    clickletterR.setPosition(290, 370);
    clickletterR.setOutlineColor(Color(71, 48, 11));
    clickletterR.setOutlineThickness(4);
    clickletterR.setLetterSpacing(6);
    clickletterM.setFont(font);
    clickletterM.setString("Press    M    to    return   to   main  menu");
    clickletterM.setScale(0.55, 0.55);
    clickletterM.setPosition(290, 390);
    clickletterM.setOutlineColor(Color(71, 48, 11));
    clickletterM.setOutlineThickness(4);
    clickletterM.setLetterSpacing(6);
    goTexture.loadFromFile("TAFB Assets/GameOverMenu.png");
    goSprite.setTexture(goTexture);
    goSprite.setPosition(222.375, 170);
    goSprite.setScale(0.75f, 0.75f);
    window.draw(goSprite);
    window.draw(clickletterR);
    window.draw(clickletterM);
    hightex.setString("High Score: " + to_string(highscore));
    scoretex.setString("Score: " + to_string(score));
}

void textapp(Text& t, Font& font, string str) {
    t.setFont(font);
    t.setString(str);                  // انا كنت بكرر كتابه نفس الكلام فعملت function واحده استعملها بدل ما اكتب كلام كتير
    t.setFillColor(Color::White);
    t.setOutlineThickness(7);
    t.setOutlineColor(Color::Black);
}
void ClickFun()
{
    static ::SoundBuffer clickBuffer;
    static ::Sound ClickSound(clickBuffer);
    clickBuffer.loadFromFile("TAFB Assets/Click.mpeg");
    ClickSound.setVolume(volume);
    ClickSound.play();
}

void BeginSound()
{
    static ::SoundBuffer BeginBuffer;
    static ::Sound BeginSound(BeginBuffer);
    BeginBuffer.loadFromFile("TAFB Assets/Begining.mpeg");
    BeginSound.setVolume(volume);
    BeginSound.play();
}

void startGame(RenderWindow& window) {
    background1.texture.loadFromFile("TAFB Assets/backgroundd.png");
    background2.texture.loadFromFile("TAFB Assets/secBackk.png");
    background3.texture.loadFromFile("TAFB Assets/Third.jpeg");
    background1.sprite.setTexture(background1.texture);
    background2.sprite.setTexture(background2.texture);
    background3.sprite.setTexture(background3.texture);
    bird.texture.loadFromFile("TAFB Assets/anaBirdd.png");
    base1.texture.loadFromFile("TAFB Assets/basee.png");
    secbase1.texture.loadFromFile("TAFB Assets/secBase.jpg.jpeg");
    tap1.texture.loadFromFile("TAFB Assets/t0.png");
    tap1.sprite.setTexture(tap1.texture);
    bird.sprite.setTexture(bird.texture);
    speaker.texture.loadFromFile("TAFB Assets/loud Speaker42.png");
    muted.texture.loadFromFile("TAFB Assets/muted speaker47.png");
    bluetoken.texture.loadFromFile("TAFB Assets/bluetoken.png");
    purpletoken.texture.loadFromFile("TAFB Assets/purpletoken.png");
    bluetoken.sprite.setTexture(bluetoken.texture);
    purpletoken.sprite.setTexture(purpletoken.texture);
    speaker.sprite.setPosition(73, 122);
    speaker.sprite.setScale(0.4f, 0.4f);
    muted.sprite.setPosition(80, 151);
    muted.sprite.setScale(0.34f, 0.34f);
    purpletoken.sprite.setPosition(34, 255);
    purpletoken.sprite.setScale(0.05f, 0.05f);
    bluetoken.sprite.setPosition(32, 300);
    bluetoken.sprite.setScale(0.05f, 0.05f);
    Aboutfont.loadFromFile("TAFB Assets/Aboutfont.ttf");
    bird.sprite.setScale(0.15f, 0.15f);
    bird.sprite.setPosition(550, 140);
    base1.sprite.setTexture(base1.texture);
    base2.sprite.setTexture(base1.texture);
    secbase1.sprite.setTexture(secbase1.texture);
    secbase2.sprite.setTexture(secbase1.texture);
    base1.sprite.setPosition(0, y);
    base2.sprite.setPosition(base1.sprite.getGlobalBounds().width, y);
    secbase1.sprite.setPosition(0, y);
    secbase2.sprite.setPosition(secbase1.sprite.getGlobalBounds().width, y);
}

void menudesign(Text menutext[], Font& font) {
    for (int i = 0; i < menu_number; i++)
    {
        if (i == 0) {                  // ليه عشان اول كلمه دي عنوان اللعبه هيبقي اكبر طبعا
            textapp(menutext[i], font, menustring[i]);
            menutext[i].setCharacterSize(90);
            menutext[i].setPosition(220, 22 + i * 56);
        }
        else {
            textapp(menutext[i], font, menustring[i]);//باقي الكلام الي في المنيو بقي
            menutext[i].setCharacterSize(50);
            menutext[i].setPosition(310, 112 + i * 67);
        }

    }
}

void levelsdesign(Text levelstext[], Font& font) {
    for (int i = 0; i < levels_number; i++)
    {
        if (i == levels_number - 1) {          //ليه عشان  فيه زرار الرجوع مكانه مختلف و هيبقي حجمه اصغر اكيد
            textapp(levelstext[i], font, levelstrings[i]);
            levelstext[i].setCharacterSize(30);
            levelstext[i].setPosition(50, 84 + i * 112);
        }
        else {
            textapp(levelstext[i], font, levelstrings[i]);     //باقي المستويات عادي
            levelstext[i].setCharacterSize(50);
            levelstext[i].setPosition(125, 84 + i * 112);
        }
    }
}

void settingsdesign(Text settingstext[], Font& font) {
    for (int i = 0; i < settings_number; i++)
    {
        if (i == settings_number - 1) {                       //نفس زرار الرجوع بردو
            textapp(settingstext[i], font, settingstrings[i]);
            settingstext[i].setCharacterSize(30);
            settingstext[i].setPosition(50, 400);
        }
        else {
            textapp(settingstext[i], font, settingstrings[i]);//باقي الاعدادات عادي
            settingstext[i].setCharacterSize(70);
            settingstext[i].setPosition(100, 50);
        }
    }
}

void aboutdesign(Text& abouttext, Text& aboutback, Font& font, Font& aboutfont, Color mycolor) {/*هنا بنشرح اللعبه بتتلعب ازاي
    و ايه الجديد الي ضيفناه فيها و شرح بيعمل ايه بردو و فكره عامه للعبه الهدف ايه و فيه زرار رجوع بردو */
    abouttext.setFont(aboutfont);
    abouttext.setCharacterSize(23);
    abouttext.setPosition(40, 40);
    abouttext.setOutlineThickness(2);
    abouttext.setOutlineColor(Color::Black);
    abouttext.setString(
        "FlappyBird Game \n\n"
        "Fly the Bird and pass obstacles without crashing.\n\n"
        "Features:\n\n"
        "-Difficulty levels (Beginner,Intermediate,Advanced)\n\n"
        "-Power-ups:\n\n"
        "    Shield protection\n\n "
        "    Reduce speed\n\n "
        "Controls:\n\n"
        "-Press Space or (+) to jump.\n\n");
    abouttext.setFillColor(Color::White);
    aboutback.setFont(font);
    aboutback.setString("Back");
    aboutback.setCharacterSize(20);
    aboutback.setPosition(50, 430);
    aboutback.setFillColor(mycolor);
    aboutback.setOutlineThickness(6);
    aboutback.setOutlineColor(Color::Black);
}

void moveup(Text move[], int& counter, int size, Color mycolor, int startindex = 0) {  /* شرح اللوجيك لما بتطلع لفوق بيقل واحد لاننا اصلا او كلمه عند الصفر
                                                                                        لو وصلنا لاقل من صفر بينقلني لاخر كلمه  يعني اعلي رقم من الاخر  */
    move[counter].setFillColor(Color::White);
    counter--;
    if (counter < startindex) {
        counter = size - 1;
    }
    move[counter].setFillColor(mycolor);
}
void movedown(Text move[], int& counter, int size, Color mycolor, int startindex = 0) {  /* شرح اللوجيك لما بتنزل لتحت بتزيد واحد لحد ما تبقي اكبر من اكبر رقم
                                                                                                                    ساعتها برجعك لاول كلمه عند الصفر  */
    move[counter].setFillColor(Color::White);
    counter++;
    if (counter >= size) {
        counter = startindex;
    }
    move[counter].setFillColor(mycolor);
}

void controlvolume(float& volume, bool increase) { //بنعلي و نوطي الصوت لو زاد اوي يقف عند 100 لو قل اوي يقف عند 0
    if (increase) {
        volume = volume + 10;
        if (volume > 100)
            volume = 100;
    }
    else {
        volume = volume - 10;
        if (volume < 0)
            volume = 0;
    }
}
void updateVolume(int& settings_counter) {
    if (settings_counter == 0) {
        if (Keyboard::isKeyPressed(Keyboard::Right)) {  //true باعت انه كده increase
            controlvolume(volume, true);
        }
        if (Keyboard::isKeyPressed(Keyboard::Left)) {   //decrease
            controlvolume(volume, false);

        }
    }
}
void volcontrol_design(RectangleShape& fill, Text& text, float volume) {    //المستطيل الي بيتحكم في الصوت
    fill.setSize(Vector2f(volume * 2.f, 20.f));
    text.setString(to_string((int)volume) + "%");
}

void speakerapp(Sprite& speaker, Sprite& muted, Texture& speakertex, Texture& mutedtex, float volume) { //بحط شكل الصوت العالي و الصوت المكتوم
    if (volume == 0) {
        muted.setTexture(mutedtex);
        muted.setColor(sf::Color::White);

        speaker.setColor(sf::Color(255, 255, 255, 0));
    }
    else {
        speaker.setTexture(speakertex);
        speaker.setColor(sf::Color::White);

        muted.setColor(sf::Color(255, 255, 255, 0));
    }
}
void menudraw(RenderWindow& window, Text menutext[]) {
    for (int i = 0; i < menu_number; i++)
    {
        window.draw(menutext[i]);
    }
}

void levelsdraw(RenderWindow& window, Text leveltext[]) {
    for (int i = 0; i < levels_number; i++)
    {
        window.draw(leveltext[i]);
    }
}
void settingsdraw(RenderWindow& window, Text settingstext[]) {
    for (int i = 0; i < settings_number; i++)
    {
        window.draw(settingstext[i]);
    }

}

void movingGround1(Time& dt) {
    base1.sprite.move(pipe_easy.velocity.x * dt.asSeconds(), 0);
    base2.sprite.move(pipe_easy.velocity.x * dt.asSeconds(), 0);
    if (base1.sprite.getPosition().x + base1.sprite.getGlobalBounds().width < 0) {
        base1.sprite.setPosition(base2.sprite.getPosition().x + base2.sprite.getGlobalBounds().width, y);
    }
    if (base2.sprite.getPosition().x + base2.sprite.getGlobalBounds().width < 0) {
        base2.sprite.setPosition(base1.sprite.getPosition().x + base1.sprite.getGlobalBounds().width, y);
    }
}

void movingGround2(Time& dt) {
    secbase1.sprite.move(pipe_intermediate.velocity.x * dt.asSeconds(), 0);
    secbase2.sprite.move(pipe_intermediate.velocity.x * dt.asSeconds(), 0);
    if (secbase1.sprite.getPosition().x + secbase1.sprite.getGlobalBounds().width < 0) {
        secbase1.sprite.setPosition(secbase2.sprite.getPosition().x + secbase2.sprite.getGlobalBounds().width, y);
    }
    if (secbase2.sprite.getPosition().x + secbase2.sprite.getGlobalBounds().width < 0) {
        secbase2.sprite.setPosition(secbase1.sprite.getPosition().x + secbase1.sprite.getGlobalBounds().width, y);
    }
}

void levelsChoosing(Time dt, int& levels_counter, RenderWindow& window) {
    if (levels_counter == 0)
    {
        level = easy;
        Draw_EasyLvl(window);
        if (!gameOver)
            movingGround1(dt);
    }
    else if (levels_counter == 1) {
        level = intermediate;
        Draw_IntermediateLvl(window);
        if (!gameOver)
            movingGround2(dt);
    }
    else if (levels_counter == 2)
    {
        level = advanced;
        Draw_AdvancedLvl(window);
    }
}

void choose_menu(int& menu_counter, int& settings_counter, Text settingstext[], Color& mycolor, RenderWindow& window) {
    if (menu_counter == 1)
        state = LEVELS;
    else if (menu_counter == 2) {
        state = SETTINGS;
        settings_counter = 1;
        settingstext[1].setFillColor(mycolor);
        settingstext[0].setFillColor(Color::White);
    }
    else if (menu_counter == 3)
        state = ABOUT;
    else if (menu_counter == 4)
        window.close();
}

void start(int levels_counter, Bird& flyingbird, bool tapped)
{
    if (levels_counter == levels_number - 1) // back
    {
        state = MENU;
    }
    else
    {
        cout << "Selected: " << levelstrings[levels_counter] << endl;
        state = PLAYING;
        score = 0;
        gameOver = false;
        gravity = false;
        flyingbird.InGround = false;
        flyingbird.playingStarted = false;
        flyingbird.velocity_y = 0;
        pipe_easy.velocity.x = -150;
        pipe_intermediate.velocity.x = -250;
        pipe_advanced.velocity.x = -310;
        pipe_easy.distance_moved = { 0, 0 };
        pipe_intermediate.distance_moved = { 0, 0 };
        pipe_advanced.distance_moved = { 0, 0 };
        if (!tapped)
        {
            tokens[currenttokenindex].sprite.setPosition(1000.f, 1000.f);
        }
        if (levels_counter == 0)
        {
            level = easy;
            Start_Pipe_EasyLvl(tapped);
            Birdframe(flyingbird, 1);
        }
        else if (levels_counter == 1)
        {
            level = intermediate;
            Start_Pipe_IntermediateLvl(tapped);
            Birdframe(flyingbird, 2);
        }
        else if (levels_counter == 2)
        {
            level = advanced;
            Start_Pipe_AdvancedLvl(tapped);
            Birdframe(flyingbird, 3);
        }
    }
}

void tap(bool& tapped, int levels_counter, RenderWindow& window, bool playingStarted)
{
    tap1.sprite.setPosition(600, 250);
    if (playingStarted)
        return;

    if (state == PLAYING && (levels_counter == 0 || levels_counter == 1 || levels_counter == 2))
    {
        if (tapped)
        {
            tap1.sprite.setColor(Color::Transparent);
        }
        else
            window.draw(tap1.sprite);
    }
}
void highlightSettings(int& settings_counter, Text settingstext[], RectangleShape& volumebar, Color& mycolor)
{
    if (settings_counter == 0) {
        volumebar.setOutlineColor(mycolor);
        volumebar.setOutlineThickness(5);
        settingstext[0].setFillColor(Color::White);
        settingstext[1].setFillColor(Color::White);

    }
    else {

        volumebar.setOutlineColor(Color::Black);
        volumebar.setOutlineThickness(2);
        settingstext[1].setFillColor(mycolor);
        settingstext[0].setFillColor(Color::White);
    }
}
void RestartGame(Bird& flyingbird, int level, float& timecounter, bool& tapped)
{
    score = 0;
    gameOver = false;
    flyingbird.InGround = false;
    flyingbird.playingStarted = false;
    flyingbird.velocity_y = 0;
    flyingbird.sprite.setPosition(100, 220);
    flyingbird.sprite.setRotation(0);
    timecounter = 0;
    tapped = false;
    flyingbird.shield = false;
    flyingbird.slow = false;
    pipe_easy.velocity.x = -150;
    pipe_intermediate.velocity.x = -250;
    pipe_advanced.velocity.x = -310;

    if (level == easy)
    {
        pipe_easy.distance_moved = { 0, 0 };
        Start_Pipe_EasyLvl(tapped);
        Birdframe(flyingbird, 1);
    }
    else if (level == intermediate)
    {
        pipe_intermediate.distance_moved = { 0, 0 };
        Start_Pipe_IntermediateLvl(tapped);
        Birdframe(flyingbird, 2);
    }
    else if (level == advanced)
    {
        pipe_advanced.distance_moved = { 0, 0 };
        Start_Pipe_AdvancedLvl(tapped);
        Birdframe(flyingbird, 3);
    }

    for (int i = 0; i < 4; i++) {
        int choice = rand() % 2;
        typeoftoken(tokens[i], choice == 0 ? slow_token : shield_token);
    }

}

void GameOverTriggered(Bird& flyingbird, float Fixedtime) // Handles bird physics and score when collision is detected and game over is triggered.
{
    flyingbird.velocity_y += flyingbird.gravity * Fixedtime;
    flyingbird.sprite.move(0, flyingbird.velocity_y * Fixedtime);
    if (flyingbird.sprite.getPosition().y + flyingbird.sprite.getGlobalBounds().height / 2 >= 394)
    {
        flyingbird.InGround = true;
        if (level == easy) {
            flyingbird.sprite.setPosition(flyingbird.sprite.getPosition().x, 398 + flyingbird.sprite.getGlobalBounds().height / 2);
        }
        else if (level == intermediate)
        {
            flyingbird.sprite.setPosition(flyingbird.sprite.getPosition().x, 385 + flyingbird.sprite.getGlobalBounds().height / 2);
        }
    }
    if (level == easy)
    {
        highscoreEasy();
        if (score > highscore)
        {
            highscore = score;
            highscoresaving(score);
        }
    }
    if (level == intermediate)
    {
        highscoreInt();
        if (score > highscore)
        {
            highscore = score;
            highscoresaving(score);
        }
    }
    if (level == advanced)
    {
        highscoreAdv();
        if (score > highscore)
        {
            highscore = score;
            highscoresaving(score);
        }
    }

}

void GameLoop(Bird& flyingbird, float Fixedtime, bool tapped, Time& dt)
{
    Updating(flyingbird, Fixedtime, level);
    if (flyingbird.slow) {
        if (flyingbird.slowClock.getElapsedTime().asSeconds() > 5.0f) {
            flyingbird.slow = false;
            reset_speed(flyingbird);
            flyingbird.token_deactivated.play();
        }
    }
    if (flyingbird.shield) {
        if (flyingbird.shieldClock.getElapsedTime().asSeconds() > 5.0f) {
            flyingbird.shield = false;
            flyingbird.token_deactivated.play();
        }
    }
    checkCollisionwithToken(flyingbird);
    checkCollisionofTokenwithPipes();
    token_respawn_delay();
    if (checkCollision(flyingbird))
    {
        if (flyingbird.shield)
        {
            gameOver = false;
            if (level == advanced && flyingbird.sprite.getPosition().y >= 450 && !gameOver)
            {
                gameOver = true;
                flyingbird.InGround = true;
            }
        }
        else {
            gameOver = true;
            flyingbird.InGround = true;
            flyingbird.hitSound.play();
        }
    }
    if (level == advanced && flyingbird.sprite.getPosition().y >= 450 && !gameOver)
    {
        gameOver = true;
        flyingbird.InGround = true;
    }

    if (flyingbird.shield && level != advanced)
    {
        if (flyingbird.sprite.getPosition().y + flyingbird.sprite.getGlobalBounds().height / 2 >= 394 && flyingbird.velocity_y > 0)
        {
            flyingbird.velocity_y = 0;

            if (level == easy) {
                flyingbird.sprite.setPosition(flyingbird.sprite.getPosition().x, 398 + flyingbird.sprite.getGlobalBounds().height / 2);
            }
            else if (level == intermediate)
            {
                flyingbird.sprite.setPosition(flyingbird.sprite.getPosition().x, 389 + flyingbird.sprite.getGlobalBounds().height / 2);
            }
        }
    }
    if (level == easy)
    {
        scoreCalcEasy(flyingbird);
        PipeMovement_EasyLvl(dt, tapped);
        tokenspeedeasy(Fixedtime, tapped);
    }
    else if (level == intermediate) {
        scoreCalcInt(flyingbird);
        PipeMovement_IntermediateLvl(dt, tapped);
        tokenspeedintermediate(Fixedtime, tapped);
    }
    else if (level == advanced) {
        scoreCalcAdv(flyingbird);
        PipeMovement_AdvancedLvl(dt, tapped);
        tokenspeedadvance(Fixedtime, tapped);
    }
}


int main() {

    RenderWindow window(VideoMode(windowWidth, windowlength), "Amazing Flappy Bird");
    window.setFramerateLimit(60);
    int menu_counter = 1;     //هنا البدايه من واحد عشان اول كلمه عنوان اصلا مش اختياريه
    int levels_counter = 0;  // دول الي بيحددوا انا واقفه عند اني كلمه
    int settings_counter = 0;
    Bird flyingbird;
    startGame(window);
    Clock clock;
    Font font;
    bool tapped = false;
    font.loadFromFile("TAFB Assets/inside.ttf");
    Text menutext[menu_number];
    Text leveltext[levels_number];
    Text settingstext[settings_number];
    menudesign(menutext, font);
    levelsdesign(leveltext, font);
    Color mycolor(255, 200, 100);
    menudesign(menutext, font);
    levelsdesign(leveltext, font);
    settingsdesign(settingstext, font);
    aboutdesign(abouttext, aboutback, font, Aboutfont, mycolor);
    menutext[menu_counter].setFillColor(mycolor);
    leveltext[levels_counter].setFillColor(mycolor);
    RectangleShape volumebar(Vector2f(200, 20));
    volumebar.setPosition(180, 170);             //المستطيل نفسه
    volumebar.setFillColor(Color(50, 50, 50));
    RectangleShape volumefill(Vector2f(volume * 2, 20)); //هو عرضه 200 يعني هو كده بيبدأ ب 100 نصه يعني
    volumefill.setPosition(180, 170);            //اللون الي بيملأ المستطيل
    volumefill.setFillColor(mycolor);
    Text volumetext;      // percentage number
    volumetext.setFont(font);
    volumetext.setCharacterSize(30);
    volumetext.setPosition(400, 165);
    volumetext.setFillColor(Color::White);
    volumetext.setOutlineThickness(3);
    volumetext.setOutlineColor(Color::Black);
    slowtexture.loadFromFile("TAFB Assets/token_slow.png");
    shieldtexture.loadFromFile("TAFB Assets/token_shield.png");
    srand(static_cast<unsigned>(time(0)));
    spawningSingleToken(tapped);
    scoretexture(font, 1, 450, 6);
    hightexture(font, 1, 330, 310);
    Clock timer;
    float timecounter = 0.0f;
    float Fixedtime = 1.0f / 60.0f;
    while (window.isOpen())
    {
        Time dt = clock.restart();
        Event event;
        Time frameTime = timer.restart();
        timecounter += frameTime.asSeconds();
        while (window.pollEvent(event))
        {
            if (event.type == Event::KeyPressed)
                if (event.key.code == Keyboard::Key::Escape)
                    window.close();

            if (event.type == Event::Resized) {
                View view(FloatRect(0, 0, 900, 504));
                window.setView(view);
            }
            if (event.type == Event::KeyPressed)
            {
                if (gameOver)
                {
                    if (event.key.code == Keyboard::R)
                    {
                        state = PLAYING;
                        RestartGame(flyingbird, level, timecounter, tapped);
                    }
                    else if (event.key.code == Keyboard::M)
                    {
                        state = MENU;
                        gameOver = false;
                        gravity = false;
                        tapped = false;
                        flyingbird.playingStarted = false;
                        flyingbird.InGround = false;
                        flyingbird.shield = false;
                        flyingbird.slow = false;
                        timecounter = 0;
                    }
                }

                if (state == MENU)
                {
                    if (event.key.code == Keyboard::Up)
                    {
                        moveup(menutext, menu_counter, menu_number, mycolor, 1);
                    }
                    if (event.key.code == Keyboard::Down) {

                        movedown(menutext, menu_counter, menu_number, mycolor, 1);

                    }
                    if (event.key.code == Keyboard::Enter) {
                        ClickFun();
                        choose_menu(menu_counter, settings_counter, settingstext, mycolor, window);
                    }
                }
                else if (state == LEVELS)
                {
                    if (event.key.code == Keyboard::Up)
                    {
                        moveup(leveltext, levels_counter, levels_number, mycolor);
                    }

                    if (event.key.code == Keyboard::Down)
                    {
                        movedown(leveltext, levels_counter, levels_number, mycolor);
                    }

                    if (event.key.code == Keyboard::Enter)
                    {
                        ClickFun();
                        start(levels_counter, flyingbird, tapped);
                    }
                }
                else if (state == SETTINGS) {

                    if (event.key.code == Keyboard::Up)
                    {
                        moveup(settingstext, settings_counter, settings_number, mycolor);
                    }

                    if (event.key.code == Keyboard::Down)
                    {
                        movedown(settingstext, settings_counter, settings_number, mycolor);

                    }

                    if (event.key.code == Keyboard::Enter && settings_counter == 1) {
                        ClickFun();
                        state = MENU;       //back
                    }
                    updateVolume(settings_counter);
                    highlightSettings(settings_counter, settingstext, volumebar, mycolor);
                    if (event.key.code == Keyboard::Enter)
                    {
                        ClickFun();
                        if (settings_counter == 1) // back
                            state = MENU;
                    }
                }

                else if (state == ABOUT) {
                    if (event.key.code == Keyboard::Enter) {
                        ClickFun();
                        state = MENU;
                    }
                }
            }
            if (event.type == Event::MouseMoved)
            {
                Vector2f MousePosition = window.mapPixelToCoords(
                    Vector2i(event.mouseMove.x, event.mouseMove.y)
                );
                if (state == MENU)
                {
                    for (int i = 1; i < menu_number; i++)
                    {
                        if (menutext[i].getGlobalBounds().contains(MousePosition))
                        {
                            for (int j = 1; j < menu_number; j++)
                                menutext[j].setFillColor(Color::White);

                            menu_counter = i;
                            menutext[i].setFillColor(mycolor);
                        }

                    }
                }
                else if (state == LEVELS) {
                    for (int i = 0; i < levels_number; i++) {
                        if (leveltext[i].getGlobalBounds().contains(MousePosition)) {
                            for (int j = 0; j < levels_number; j++)
                                leveltext[j].setFillColor(Color::White);

                            levels_counter = i;
                            leveltext[i].setFillColor(mycolor);
                        }
                    }
                }
                else if (state == SETTINGS)
                {
                    for (int j = 0; j < settings_counter; j++)
                        settingstext[j].setFillColor(Color::White);

                    if (settingstext[1].getGlobalBounds().contains(MousePosition))
                    {
                        settingstext[1].setFillColor(mycolor);
                    }
                    else {
                        settingstext[1].setFillColor(Color::White);
                    }
                }
                else if (state == ABOUT)
                {
                    if (aboutback.getGlobalBounds().contains(MousePosition))
                        aboutback.setFillColor(mycolor);
                    else
                        aboutback.setFillColor(Color::White);

                }
            }
            if (event.type == Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == Mouse::Left)
                {
                    Vector2f MousePosition = window.mapPixelToCoords(
                        Vector2i(event.mouseButton.x, event.mouseButton.y));
                    if (state == MENU)
                    {
                        for (int i = 1; i < menu_number; i++)
                        {
                            if (menutext[i].getGlobalBounds().contains(MousePosition))
                            {
                                if (i == 1)
                                {
                                    state = LEVELS;
                                    ClickFun();
                                }
                                if (i == 2)
                                {
                                    state = SETTINGS;
                                    ClickFun();
                                }
                                if (i == 3)
                                {
                                    state = ABOUT;
                                    ClickFun();
                                }
                                if (i == 4) window.close();
                            }
                        }
                    }
                    else if (state == ABOUT)
                    {
                        if (aboutback.getGlobalBounds().contains(MousePosition))
                        {
                            ClickFun();
                            state = MENU;
                        }
                    }
                    else if (state == SETTINGS)
                    {
                        if (settingstext[1].getGlobalBounds().contains(MousePosition))
                        {
                            ClickFun();
                            state = MENU;
                        }
                    }
                    else if (state == LEVELS)
                    {
                        for (int i = 0; i < levels_number; i++)
                        {
                            if (leveltext[i].getGlobalBounds().contains(MousePosition))
                            {
                                ClickFun();
                                levels_counter = i;
                                start(levels_counter, flyingbird, tapped);
                            }
                        }
                    }
                }

                if (event.type == Event::Closed)
                    window.close();
            }
            if (event.type == Event::KeyPressed)
            {
                if (!gameOver)
                {
                    if (!flyingbird.InGround)
                    {
                        if (state == PLAYING) {
                            if (event.key.code == Keyboard::Space || event.key.code == Keyboard::Add)
                            {
                                Birdsound(flyingbird, level + 1);
                                if (!flyingbird.playingStarted)
                                    BeginSound();
                                tapped = true;
                                flyingbird.playingStarted = true;
                                gravity = true;
                            }
                        }
                    }
                }
            }
        }
        while (timecounter >= Fixedtime)
        {
            if (!gameOver && state == PLAYING)
                GameLoop(flyingbird, Fixedtime, tapped, dt);

            else if (gameOver && state == PLAYING)
                GameOverTriggered(flyingbird, Fixedtime);

            timecounter -= Fixedtime;
        }
        window.clear();
        window.draw(background1.sprite);
        if (state == MENU) {
            menudraw(window, menutext);
            window.draw(bird.sprite);
        }
        else if (state == LEVELS) {
            levelsdraw(window, leveltext);
        }
        else if (state == SETTINGS)
        {
            settingsdraw(window, settingstext);
            speakerapp(speaker.sprite, muted.sprite, speaker.texture, muted.texture, volume);
            volcontrol_design(volumefill, volumetext, volume);
            window.draw(volumebar);
            window.draw(volumefill);
            window.draw(volumetext);
            window.draw(speaker.sprite);
            window.draw(muted.sprite);
        }
        else if (state == ABOUT) {
            window.draw(purpletoken.sprite);
            window.draw(bluetoken.sprite);
            window.draw(abouttext);
            window.draw(aboutback);
        }

        if (state == PLAYING) {
            levelsChoosing(dt, levels_counter, window);
            drawtoken(currenttokenindex, window);
            window.draw(flyingbird.sprite);
            tap(tapped, levels_counter, window, flyingbird.playingStarted);
            if (!gameOver) {
                scoretex.setString(to_string(score));
                scoretex.setPosition(450, 6);
                window.draw(scoretex);
            }
            else {
                scoretex.setString("Score: " + to_string(score));
                scoretex.setPosition(380, 230);
                hightex.setString("High Score: " + to_string(highscore));
                hightex.setPosition(350, 290);
                gameoverText(window, font);
                GameOverMenu(window, font);
                window.draw(scoretex);
                window.draw(hightex);
            }
        }
        window.display();
    }
}