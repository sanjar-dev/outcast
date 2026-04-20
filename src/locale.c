#include "shared.h"

// const char *string_prologue[][LANGUAGE_MAX] = {
// 	{
// 		"Hey there,",
// 		"Hope you're having fun.",
// 	},
// 	{
// 		"Привет,",
// 		"Надеюсь тебе весело.",
// 	}
// };

const char *string_interact[LANGUAGE_MAX] = {
	"Action",
	"Действие"
};

const char *string_skip_prologue[LANGUAGE_MAX] = {
	"Press Space to skip",
	"Нажмите Space чтобы пропустить"
};

const char *string_prologue[LANGUAGE_MAX][4] = {
	{
		"...",
		"(This item has a special ability.)",
		"(You can feel it reading your thoughts.)",
		"... how far do I have to go?",
	},
	{
		"...",
		"(Этот предмет обладает особым умением.)",
		"(Вы чувствуете как он читает ваши мысли.)",
		"... как долго еще идти?",
	}
};

const char *string_got_echo_shard[LANGUAGE_MAX] = {
	"You got Echo Shard.",
	"Вы получили Осколок Эха."
};

const char *string_room_depths_2[LANGUAGE_MAX] = {
	"- DEPTHS 2 -",
	"- ГЛУБНИ 2 -"
};

const char *string_room_depths_1[LANGUAGE_MAX] = {
	"- DEPTHS 1 -",
	"- ГЛУБНИ 1 -"
};

const char *string_room_surface[LANGUAGE_MAX] = {
	"- SURFACE -",
	"- ПОВЕРХНОСТЬ -"
};

const char *string_start_game[LANGUAGE_MAX] = {
	"- START GAME -",
	"- НАЧАТЬ ИГРУ -"
};

const char *string_all_dead[LANGUAGE_MAX][2] = {
	{
		"Pant... pant...",
		"I think everyone's dead.",
	},
	{
		"Эх... хэх...",
		"Я думаю все мертвы."
	}
};

const char *string_rose[LANGUAGE_MAX][5] = {
	{
		"You're an outcast too, huh?",
		"Everyone kept telling how dangerous it was.",
		"Yet, I still went.",
		"I can't turn back now.",
		"I must help. I must."
	},
	{
		"Ты тоже изгой, да?",
		"Все всё время говорили как опасно это будет.",
		"И все равно, я пошла.",
		"Теперь я не могу пойти назад.",
		"Я должна помочь. Я должна."
	},
};

const char *string_attack_tutorial[LANGUAGE_MAX] = {
	"To attack, press Z or LMB.",
	"Чтобы аттаковать, нажмите Z либо ЛКМ."
};

const char *string_credits[LANGUAGE_MAX][16] = {
	{
		"$star",
		"Your wish is granted.",
		"",
		"[ CREATOR ]",
		"Solstice Enigma",
		"",
		"[ CREATED WITH ]",
		"raylib",
		"",
		"[ ADDITIONAL CREDITS ]",
		"HitCtrl",
		"Will Leamon",
		"",
		"Thanks for playing!",
		"I've had fun making it.",
		"Made for GameCon Game Jam 2026.",
	},
	{
		"$star",
		"Ваше желание исполнено.",
		"",
		"[ СОЗДАТЕЛЬ ]",
		"Solstice Enigma",
		"",
		"[ СОЗДАНО С ПОМОЩЬЮ ]",
		"raylib",
		"",
		"[ ДОПОЛН. АССЕТЫ ]",
		"HitCtrl",
		"Will Leamon",
		"",
		"Спасибо за игру!",
		"Мне было весело над ней работать.",
		"Создано для GameCon Game Jam 2026.",
	}
};
