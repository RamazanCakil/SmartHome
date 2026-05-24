#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ==========================================
 * 1. AST (AÐAÇ) ÝÇÝN YAPI (STRUCT) TANIMLARI
 * ========================================== */

// Yaprak Düðüm: Gerçekleþecek eylem
typedef struct ActionNode {
    char command[32];
    char target[32];
    struct ActionNode* next; // Ýç içe/ardýþýk eylemler için iþaretçi
} ActionNode;

// Dal Düðüm: Karar mekanizmasý
typedef struct RuleNode {
    char variable[32];
    char operator[4];
    char value[32];
    ActionNode* action;      // Þart saðlanýrsa çalýþacak eylemler (Baðlý Liste)
    struct RuleNode* next;   // Sonraki kural bloðu
} RuleNode;


/* ==========================================
 * 2. SÝSTEM DURUMU (SAHTE SENSÖR VERÝLERÝ)
 * ========================================== */
char ev_saati[] = "19:30";
int ev_sicakligi = 20;


/* ==========================================
 * 3. PARSER (AYRIÞTIRICI)
 * Kodu satýr satýr okuyup bellek aðacýný (AST) oluþturur.
 * ========================================== */
RuleNode* parse_homeflow(char* script) {
    RuleNode* root = NULL;
    RuleNode* current_rule = NULL;
    
    // Kodu satýr satýr ayýr
    char* line = strtok(script, "\n");
    
    while (line != NULL) {
        char keyword[32], var[32], op[4], val[32];
        int chars_read = 0; // Ýlk aþamada kaç harf okuduðumuzu tutacak
        
        // 1. AÞAMA: Sadece kural kýsmýný oku (TETIKLEYICI Saat == 19:30)
        // %n operatörü okumanýn nerede bittiðini chars_read içine yazar
        if (sscanf(line, "%s %s %s %s%n", keyword, var, op, val, &chars_read) >= 4) {
            
            if (strcmp(keyword, "TETIKLEYICI") == 0) {
                
                // Yeni bir kural (Rule) vagonu için bellekte yer ayýr
                RuleNode* new_rule = (RuleNode*)malloc(sizeof(RuleNode));
                strcpy(new_rule->variable, var);
                strcpy(new_rule->operator, op);
                strcpy(new_rule->value, val);
                new_rule->action = NULL;
                new_rule->next = NULL;
                
                ActionNode* current_action = NULL; // Eylem treninin kuyruk takipçisi
                
                // 2. AÞAMA: Metnin geri kalanýný eylemler olarak döngüyle oku
                char* kalan_metin = line + chars_read; // Kalan metnin baþlangýç adresine atla
                char colon[2], cmd[32], target[32];
                int ilerleme = 0;
                
                // Kalan metinde ": KOMUT HEDEF" üçlüsü bulduðu sürece dön
                while (sscanf(kalan_metin, "%s %s %s%n", colon, cmd, target, &ilerleme) == 3) {
                    
                    // Yeni bir eylem (Action) vagonu için bellekte yer ayýr
                    ActionNode* new_action = (ActionNode*)malloc(sizeof(ActionNode));
                    strcpy(new_action->command, cmd);
                    strcpy(new_action->target, target);
                    new_action->next = NULL;
                    
                    // Vagonu eylem trenine (Linked List) baðla
                    if (new_rule->action == NULL) {
                        new_rule->action = new_action; // Ýlk eylemse kurala baðla
                        current_action = new_action;   // Ýþçiyi üstüne çýkar
                    } else {
                        current_action->next = new_action; // Sonraki eylemse zincirin sonuna ekle
                        current_action = new_action;       // Ýþçiyi yeni sona kaydýr
                    }
                    
                    // Okuduðumuz kelimeleri atlayýp metinde ileriye doðru kay
                    kalan_metin = kalan_metin + ilerleme; 
                }
                
                // 3. AÞAMA: Oluþan tam kural bloðunu Ana Trene (AST) ekle
                if (root == NULL) {
                    root = new_rule;
                    current_rule = root;
                } else {
                    current_rule->next = new_rule;
                    current_rule = new_rule;
                }
            }
        }
        line = strtok(NULL, "\n"); // Sonraki satýra geç
    }
    return root;
}


/* ==========================================
 * 4. INTERPRETER (YORUMLAYICI)
 * ========================================== */
void evaluate_ast(RuleNode* root) {
    RuleNode* current = root;
    
    while (current != NULL) {
        int condition_met = 0;
        
        // Koþullarý deðerlendir
        if (strcmp(current->variable, "Saat") == 0 && strcmp(current->operator, "==") == 0) {
            condition_met = (strcmp(ev_saati, current->value) == 0);
        }
        else if (strcmp(current->variable, "Sicaklik") == 0 && strcmp(current->operator, "<") == 0) {
            condition_met = (ev_sicakligi < atoi(current->value));
        }
        
        // Eðer koþul doðruysa, baðlý olan TÜM eylemleri sýrayla çalýþtýr
        if (condition_met) {
            ActionNode* action = current->action;
            
            while (action != NULL) {
                if (strcmp(action->command, "ISIKLARI_AC") == 0) {
                    printf("[C MOTORU] -> API CAGRISI: %s isiklari acildi.\n", action->target);
                }
                else if (strcmp(action->command, "KLIMA_CALISTIR") == 0) {
                    printf("[C MOTORU] -> API CAGRISI: %s klimasi calistirildi.\n", action->target);
                }
                else if (strcmp(action->command, "PERDELERI_KAPAT") == 0) {
                    printf("[C MOTORU] -> API CAGRISI: %s perdeleri kapatildi.\n", action->target);
                }
                else if (strcmp(action->command, "PERDELERI_AC") == 0) {
                    printf("[C MOTORU] -> API CAGRISI: %s perdeleri acildi.\n", action->target);
                }
                
                action = action->next; // Zincirdeki BÝR SONRAKÝ eyleme geç
            }
        }
        
        current = current->next; // Bir sonraki tetikleyiciye geç
    }
}


/* ==========================================
 * 5. MAIN (KULLANIM)
 * ========================================== */
int main() {
    // KULLANICI KODU: Ýlk satýrda iki ayrý eylem var!
    char kullanici_kodu[] = 
        "TETIKLEYICI Saat == 19:30 : ISIKLARI_AC Salon : PERDELERI_KAPAT Salon\n"
        "TETIKLEYICI Sicaklik < 22 : KLIMA_CALISTIR Kombi\n"
        "TETIKLEYICI Saat == 08:00 : ISIKLARI_AC YatakOdasi : PERDELERI_AC YatakOdasi\n";
    
    printf("--- 1. PARSING ASAMASI ---\n");
    RuleNode* ast_root = parse_homeflow(kullanici_kodu);
    printf("AST (Agac) bellekte coklu eylemlerle birlikte olusturuldu.\n\n");
    
    printf("--- 2. INTERPRETING ASAMASI ---\n");
    evaluate_ast(ast_root);
    
    return 0;
}
