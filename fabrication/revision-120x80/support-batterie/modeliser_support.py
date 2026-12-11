# SPDX-License-Identifier: MIT
"""Blender 5.x: blender -b --python modeliser_support.py"""
from math import cos, pi, sin
from pathlib import Path

import bmesh
import bpy
from mathutils import Quaternion, Vector

DOSSIER = Path(__file__).resolve().parent
# Millimètres. Les cotes du boîtier et de la batterie sont indépendantes.
BATTERIE = (85.0, 110.0, 25.0)
JEU_PAR_FACE = 1.2
DECALAGE_BATTERIE_X = 4.0
PIED_BUTEES = 4.8
ENTRAXE_NOMINAL = 86.0
COURSE_PAR_VIS = 8.5
LARGEUR_LUMIERE = 5.2
EPAISSEUR_EMBASE = 4.4
PLAN_APPUI_BATTERIE = 8.4
SANGLE = 15.0
HAUTEUR_BOSSAGES_ESTIMEE = 7.0

BX, BY, BZ = BATTERIE
DEMI_LARGEUR = BX / 2 + JEU_PAR_FACE
DEMI_LONGUEUR = BY / 2 + JEU_PAR_FACE
BORD_EMBASE = max(DEMI_LONGUEUR + 3.6, ENTRAXE_NOMINAL / 2 + COURSE_PAR_VIS + LARGEUR_LUMIERE / 2 + 3.5)


def bloc(nom, centre, dimensions):
    bpy.ops.mesh.primitive_cube_add(size=1, location=centre)
    objet = bpy.context.object
    objet.name = nom
    objet.dimensions = dimensions
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    return objet


def cylindre(nom, centre, diametre, hauteur, axe='Z'):
    rotation = {'X': (0, pi / 2, 0), 'Y': (pi / 2, 0, 0), 'Z': (0, 0, 0)}
    bpy.ops.mesh.primitive_cylinder_add(
        vertices=48, radius=diametre / 2, depth=hauteur, location=centre, rotation=rotation[axe]
    )
    objet = bpy.context.object
    objet.name = nom
    return objet


def booleen(objet, autre, operation):
    bpy.context.view_layer.objects.active = objet
    mod = objet.modifiers.new(operation, 'BOOLEAN')
    mod.operation = operation
    mod.solver = 'EXACT'
    mod.object = autre
    bpy.ops.object.modifier_apply(modifier=mod.name)
    bpy.data.objects.remove(autre, do_unlink=True)


def capsule(x, y, largeur, course, z_min, z_max):
    rayon = largeur / 2
    contour = []
    for sens, angle_depart in ((1, 0), (-1, pi)):
        for indice in range(25):
            angle = angle_depart + pi * indice / 24
            contour.append((x + rayon * cos(angle), y + sens * course + rayon * sin(angle)))
    n = len(contour)
    sommets = [(px, py, z) for z in (z_min, z_max) for px, py in contour]
    faces = [tuple(reversed(range(n))), tuple(range(n, 2 * n))]
    faces.extend((i, (i + 1) % n, (i + 1) % n + n, i + n) for i in range(n))
    mesh = bpy.data.meshes.new("Profil de lumière")
    mesh.from_pydata(sommets, [], faces)
    objet = bpy.data.objects.new("Outil de perçage oblong", mesh)
    bpy.context.collection.objects.link(objet)
    return objet


def percages(objet):
    for sens in (-1, 1):
        decoupe = capsule(0, sens * ENTRAXE_NOMINAL / 2, LARGEUR_LUMIERE, COURSE_PAR_VIS, -1, 18)
        booleen(objet, decoupe, 'DIFFERENCE')


def construire_support():
    sommet_butees = PLAN_APPUI_BATTERIE + 6.0
    centre_butees = (PIED_BUTEES + sommet_butees) / 2
    hauteur_butees = sommet_butees - PIED_BUTEES
    support = bloc("Berceau à visser", (0, 0, EPAISSEUR_EMBASE / 2), (19, BORD_EMBASE * 2, EPAISSEUR_EMBASE))
    for sens in (-1, 1):
        traverse = bloc(
            "Traverse",
            (DECALAGE_BATTERIE_X, sens * (DEMI_LONGUEUR - 5), 2.8),
            (2 * DEMI_LARGEUR + 1.5, 11, 5.6),
        )
        booleen(support, traverse, 'UNION')
    for cote in (-1, 1):
        axe = DECALAGE_BATTERIE_X + cote * (DEMI_LARGEUR - 3.5)
        booleen(support, bloc("Rail d’appui", (axe, 0, PLAN_APPUI_BATTERIE / 2), (13.5, DEMI_LONGUEUR * 2 + 4, PLAN_APPUI_BATTERIE)), 'UNION')
        for sens in (-1, 1):
            butee = bloc(
                "Butée latérale",
                (DECALAGE_BATTERIE_X + cote * (DEMI_LARGEUR + 1.55), sens * 33, centre_butees),
                (3.1, 26, hauteur_butees),
            )
            booleen(support, butee, 'UNION')
            butee = bloc(
                "Butée de bout",
                (DECALAGE_BATTERIE_X + cote * (DEMI_LARGEUR - 9), sens * (DEMI_LONGUEUR + 1.5), centre_butees),
                (17, 3, hauteur_butees),
            )
            booleen(support, butee, 'UNION')
        axe_sangle = DECALAGE_BATTERIE_X + cote * (DEMI_LARGEUR + 1.55)
        booleen(support, bloc("Oreille de sangle", (axe_sangle - cote * 0.6, 0, 3.1), (10.5, SANGLE + 9, 6.2)), 'UNION')
        booleen(support, capsule(axe_sangle, 0, 3.5, (SANGLE - 1) / 2, -1, 11), 'DIFFERENCE')
    percages(support)
    return support


def verifie_et_exporte(objet, fichier):
    mesh = bmesh.new()
    mesh.from_mesh(objet.data)
    visitables = set(mesh.verts)
    pile = [visitables.pop()]
    while pile:
        sommet = pile.pop()
        for arete in sommet.link_edges:
            voisin = arete.other_vert(sommet)
            if voisin in visitables:
                visitables.remove(voisin)
                pile.append(voisin)
    volume = mesh.calc_volume(signed=True)
    if visitables or any(not ar.is_manifold for ar in mesh.edges) or volume <= 0:
        raise ValueError(f"{objet.name} doit être un volume fermé et connecté")
    print(f"{objet.name} : {tuple(round(cote, 2) for cote in objet.dimensions)} mm, {volume/1000:.2f} cm³", flush=True)
    mesh.free()
    bpy.ops.object.select_all(action='DESELECT')
    objet.select_set(True)
    bpy.context.view_layer.objects.active = objet
    bpy.ops.wm.stl_export(filepath=str(DOSSIER / fichier), export_selected_objects=True)


def couleur(objet, rgb, chanfrein=0):
    materiau = bpy.data.materials.new(objet.name)
    materiau.diffuse_color = (*rgb, 1)
    objet.data.materials.clear()
    objet.data.materials.append(materiau)
    if chanfrein > 0:
        mod = objet.modifiers.new("Arêtes adoucies pour le rendu", 'BEVEL')
        mod.width = chanfrein
        mod.segments = 3
    return objet


def camera_et_apercu(scene, cible, direction, cadre):
    cible = Vector(cible)
    bpy.ops.object.camera_add(location=cible + Vector(direction) * 240)
    camera = bpy.context.object
    camera.rotation_euler = (cible - camera.location).to_track_quat('-Z', 'Y').to_euler()
    camera.data.type = 'ORTHO'
    camera.data.ortho_scale = cadre
    camera.data.clip_end = 2000
    scene.camera = camera
    scene.render.engine = 'BLENDER_WORKBENCH'
    scene.render.resolution_x = 1300
    scene.render.resolution_y = 1120
    scene.render.resolution_percentage = 100
    scene.render.image_settings.file_format = 'PNG'
    scene.unit_settings.system = 'METRIC'
    scene.unit_settings.scale_length = 0.001
    scene.unit_settings.length_unit = 'MILLIMETERS'
    scene.world = bpy.data.worlds.new("Fond clair")
    scene.world.color = (0.53, 0.56, 0.62)
    shading = scene.display.shading
    shading.light = 'STUDIO'
    shading.color_type = 'MATERIAL'
    shading.background_type = 'WORLD'
    shading.show_shadows = True
    shading.show_cavity = True
    shading.cavity_type = 'BOTH'
    shading.curvature_ridge_factor = 1.0
    shading.curvature_valley_factor = 0.8
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type == 'VIEW_3D':
                space = area.spaces.active
                space.clip_end = 2000
                space.region_3d.view_distance = cadre
                space.region_3d.view_location = cible
                space.region_3d.view_rotation = Quaternion(camera.rotation_euler.to_quaternion())


def montage(support):
    gris = (0.59, 0.62, 0.67)
    sombre = (0.21, 0.25, 0.31)
    vert = (0.04, 0.52, 0.31)
    # Boîtier et accessoires schématiques. Mesurer les points réels avant impression.
    caisse = bloc("Diall 3013BD · enveloppe indicative", (0, 0, 30.5), (135, 160, 61))
    booleen(caisse, bloc("Intérieur indicatif", (0, 0, 35), (125, 150, 65)), 'DIFFERENCE')
    couleur(caisse, gris, 1.1)
    for cote in (-1, 1):
        for y in (-47, 0, 47):
            couleur(cylindre("Passe-câble latéral (repère)", (cote * 62.7, y, 34), 31.7, 6, 'X'), sombre, 1.4)
        for x in (-30, 30):
            couleur(cylindre("Passe-câble d’extrémité (repère)", (x, cote * 75, 34), 33, 6, 'Y'), sombre, 1.4)
        couleur(cylindre("Bossage central estimé", (0, cote * ENTRAXE_NOMINAL / 2, 4), 9, 6), gris, 0.45)
    radar = bloc("Berceau radar déjà imprimé · volume indicatif", (-58.5, 12, 36), (5, 55, 24))
    booleen(radar, bloc("Ouverture du berceau", (-58.5, 12, 36), (8, 41, 15)), 'DIFFERENCE')
    couleur(radar, sombre, 0.6)
    couleur(bloc("Carte du radar · volume indicatif", (-54, 18, 35), (2.5, 16, 22)), vert, 0.5)

    copie = support.copy()
    copie.data = support.data.copy()
    bpy.context.collection.objects.link(copie)
    copie.location.z += HAUTEUR_BOSSAGES_ESTIMEE
    pied_batterie = HAUTEUR_BOSSAGES_ESTIMEE + PLAN_APPUI_BATTERIE
    couleur(bloc("Batterie de référence 110 × 85 × 25", (DECALAGE_BATTERIE_X, 0, pied_batterie + BZ / 2), BATTERIE), (0.83, 0.85, 0.91), 2.2)
    couleur(bloc("Fiche côté batterie · réserve indicative", (DECALAGE_BATTERIE_X, -62, pied_batterie + 12), (12, 14, 8)), sombre, 1)
    # Trajet indicatif du câble 5 V entre la fiche et le radar.
    faisceau = bpy.data.curves.new("Trajet indicatif 5 V", type='CURVE')
    faisceau.dimensions = '3D'
    faisceau.bevel_depth = 1.15
    trace = faisceau.splines.new('BEZIER')
    trajet = [
        (DECALAGE_BATTERIE_X, -68, pied_batterie + 12),
        (-24, -67, 25), (-43, -53, 25), (-53, -29, 22), (-53, 9, 25), (-54, 15, 25),
    ]
    trace.bezier_points.add(len(trajet) - 1)
    for point, position in zip(trace.bezier_points, trajet):
        point.co = position
        point.handle_left_type = 'AUTO'
        point.handle_right_type = 'AUTO'
    cable = bpy.data.objects.new("Câble 5 V du radar · trajet indicatif", faisceau)
    bpy.context.collection.objects.link(cable)
    couleur(cable, (0.62, 0.21, 0.035))

    hauteur_sangle = pied_batterie + BZ + 0.5
    axe = DEMI_LARGEUR + 1.55
    couleur(bloc("Sangle auto-agrippante · dessus", (DECALAGE_BATTERIE_X, 0, hauteur_sangle), (2 * axe, SANGLE, 1.0)), vert, 0.4)
    for cote in (-1, 1):
        couleur(bloc("Sangle · passage dans la lumière", (DECALAGE_BATTERIE_X + cote * axe, 0, (hauteur_sangle + HAUTEUR_BOSSAGES_ESTIMEE) / 2), (1.2, SANGLE, hauteur_sangle - HAUTEUR_BOSSAGES_ESTIMEE)), vert, 0.4)


bpy.ops.wm.read_factory_settings(use_empty=True)
scene_piece = bpy.context.scene
scene_piece.name = "01 · Support à imprimer"
support = construire_support()
verifie_et_exporte(support, "Support_batterie_Diall_3013BD_V1.stl")
couleur(support, (0.22, 0.25, 0.31))
camera_et_apercu(scene_piece, (3, 0, 4), (0.78, -1.02, 1.9), 158)
scene_piece.render.filepath = "//Support_batterie.png"

scene_gabarit = bpy.data.scenes.new("03 · Gabarit des vis")
bpy.context.window.scene = scene_gabarit
gabarit = bloc("Gabarit des deux fixations au fond", (0, 0, 1.15), (19, BORD_EMBASE * 2, 2.3))
percages(gabarit)
verifie_et_exporte(gabarit, "Gabarit_vis_Diall_3013BD.stl")

scene_montage = bpy.data.scenes.new("02 · Radar BLE sur batterie")
bpy.context.window.scene = scene_montage
montage(support)
camera_et_apercu(scene_montage, (0, 0, 22), (0.40, -0.48, 2.3), 230)
scene_montage.render.filepath = "//Batterie_dans_boite.png"

bpy.context.window.scene = scene_piece
bpy.ops.object.select_all(action='DESELECT')
support.select_set(True)
bpy.context.view_layer.objects.active = support
bpy.context.preferences.filepaths.save_version = 0
bpy.ops.wm.save_as_mainfile(filepath=str(DOSSIER / "Support_batterie_Diall_3013BD.blend"))
for scene in (scene_piece, scene_montage):
    bpy.ops.render.render(scene=scene.name, write_still=True)
