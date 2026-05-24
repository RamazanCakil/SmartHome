#include <stdio.h>
#include <stdlib.h>
#include <string.h>



typedef struct ActionNode {
    char command[32];
    char target[32];
    struct ActionNode* next; 
} ActionNode;


typedef struct RuleNode {
    char variable[32];
    char operator[4];
    char value[32];
    ActionNode* action;      
    struct RuleNode* next;   
} RuleNode;



char ev_saati[] = "19:30";
int ev_sicakligi = 20;




RuleNode* parse_homeflow(char* script) {
    RuleNode* root = NULL;
    RuleNode* current_rule = NULL;
    
    // Kodu satýr satýr ayýr
    char* line = strtok(script, "\n");
    
    while (line != NULL) {
        char keyword[32], var[32], op[4], val[32];
        int chars_read = 0; 
        
      
        if (sscanf(line, "%s %s %s %s%n", keyword, var, op, val, &chars_read) >= 4) {
            
            if (strcmp(keyword, "TETIKLEYICI") == 0) {
                
                
                RuleNode* new_rule = (RuleNode*)malloc(sizeof(RuleNode));
                strcpy(new_rule->variable, var);
                strcpy(new_rule->operator, op);
                strcpy(new_rule->value, val);
                new_rule->action = NULL;
                new_rule->next = NULL;
                
                ActionNode* current_action = NULL; 
                
                
                char* kalan_metin = line + chars_read; 
                char colon[2], cmd[32], target[32];
                int ilerleme = 0;
                
                
                while (sscanf(kalan_metin, "%s %s %s%n", colon, cmd, target, &ilerleme) == 3) {
                    
                    
                    ActionNode* new_action = (ActionNode*)malloc(sizeof(ActionNode));
                    strcpy(new_action->command, cmd);
                    strcpy(new_action->target, target);
                    new_action->next = NULL;
                    
                    
                    if (new_rule->action == NULL) {
                        new_rule->action = new_action; 
                        current_action = new_action;   
                    } else {
                        current_action->next = new_action; 
                        current_action = new_action;       
                    }
                    
                    
                    kalan_metin = kalan_metin + ilerleme; 
                }
                
                
                if (root == NULL) {
                    root = new_rule;
                    current_rule = root;
                } else {
                    current_rule->next = new_rule;
                    current_rule = new_rule;
                }
            }
        }
        line = strtok(NULL, "\n"); 
    }
    return root;
}




void evaluate_ast(RuleNode* root) {
    RuleNode* current = root;
    
    while (current != NULL) {
        int condition_met = 0;
        
        
        if (strcmp(current->variable, "Saat") == 0 && strcmp(current->operator, "==") == 0) {
            condition_met = (strcmp(ev_saati, current->value) == 0);
        }
        else if (strcmp(current->variable, "Sicaklik") == 0 && strcmp(current->operator, "<") == 0) {
            condition_met = (ev_sicakligi < atoi(current->value));
        }
        
        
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
                
                action = action->next; 
            }
        }
        
        current = current->next; 
    }
}



int main() {
    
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
