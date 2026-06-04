// =======================================================
// GARRA DE MICROGRAVIDADE - CAGE GRIP V2 (PROJETO COMPLETO)
// =======================================================

$fn = 50; 

// 1. VARIÁVEIS PARAMÉTRICAS GERAIS
espessura_parede = 4;
comprimento_braco = 55;
abertura_berco = 35;

// 2. DIMENSÕES DO MICRO SERVO 9G (Padrão SG90)
servo_comp = 23.5;
servo_larg = 12.5;
servo_alt = 22.5;

// MÓDULO 1: Alojamento Avançado do Motor
module base_servo_avancada() {
    difference() {
        minkowski() {
            cube([servo_comp + espessura_parede, servo_larg + espessura_parede, servo_alt - 2], center=true);
            cylinder(r=1.5, h=2, center=true);
        }
        cube([servo_comp, servo_larg, servo_alt + 10], center=true);
        translate([servo_comp/2 + 2, 0, 0]) cylinder(r=1, h=30, center=true);
        translate([-servo_comp/2 - 2, 0, 0]) cylinder(r=1, h=30, center=true);
        translate([servo_comp/2, 0, -servo_alt/2]) cube([12, 8, 10], center=true);
    }
}

// MÓDULO 2: Braço Estático com Engenharia Estrutural
module braco_estatico_estrutural() {
    difference() {
        union() {
            translate([(servo_comp/2) + (comprimento_braco/2), (servo_larg/2) + espessura_parede, 0]) {
                cube([comprimento_braco, espessura_parede, servo_alt], center=true);
                translate([comprimento_braco/2, abertura_berco/3, 0])
                    rotate([0, 0, 45])
                        cube([espessura_parede, abertura_berco, servo_alt], center=true);
            }
        }
        for (i = [18 : 12 : comprimento_braco + 8]) {
            translate([i, (servo_larg/2) + espessura_parede, 0])
                rotate([90, 0, 0])
                    cylinder(r=4, h=20, center=true);
        }
    }
}

// MÓDULO 3: Dedo Móvel Articulado (A Gaiola)
module dedo_movel() {
    translate([-(servo_comp/2) + 6, (servo_larg/2) + 6, servo_alt/2 + 2]) {
        difference() {
            union() {
                cylinder(r=7, h=espessura_parede, center=true);
                translate([18, 10, 0])
                    rotate([0, 0, 30])
                        cube([40, espessura_parede, espessura_parede], center=true);
                translate([32, 25, 0])
                    rotate([0, 0, -25])
                        cube([25, espessura_parede, espessura_parede], center=true);
            }
            cylinder(r=2.5, h=15, center=true);
        }
    }
}

// =======================================================
// RENDERIZAÇÃO FINAL (Apresentação Visual do Projeto)
// =======================================================
union() {
    base_servo_avancada();
    braco_estatico_estrutural();
    color("orange") dedo_movel();
}