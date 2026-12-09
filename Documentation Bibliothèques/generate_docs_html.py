from pathlib import Path
import re


BASE = Path(__file__).resolve().parent


FILES = [
    ('Documentation_OutilsBoutons.md', 'Documentation_OutilsBoutons.html'),
    ('Documentation_OutilsDessin.md', 'Documentation_OutilsDessin.html'),
    ('Documentation_OutilsZoneTexte.md', 'Documentation_OutilsZoneTexte.html'),
    ('guidePriseEnMain.md', 'guidePriseEnMain.html'),
]


css = """
body {
    font-family: Arial, Helvetica, sans-serif;
    line-height: 1.5;
    margin: 2rem;
    color: #222;
    background: white;
}

h1,h2,h3,h4,h5,h6 {
    color:#1a1a1a;
    margin-top:1.6rem;
}

p {
    margin:0.8rem 0;
}

ul {
    margin-left:1.5rem;
}

table {
    border-collapse:collapse;
    width:100%;
    margin:1rem 0;
}

th, td {
    border:1px solid #999;
    padding:0.6rem 0.8rem;
    text-align:left;
}

th {
    background:#eeeeee;
}

code {
    font-family: Consolas, monospace;
    background:#f5f5f5;
    padding:0.15rem 0.3rem;
    border-radius:3px;
}

pre {
    background:#f5f5f5;
    padding:1rem;
    border:1px solid #ddd;
    overflow-x:auto;
}

hr {
    border:none;
    border-top:1px solid #ddd;
    margin:1.5rem 0;
}
"""


def slugify(text):

    text = re.sub(r'<.*?>', '', text)
    text = text.lower().strip()
    text = re.sub(r'\s+', '-', text)
    text = re.sub(r'[^a-z0-9_-]', '', text)

    return text



def inline(text):

    # Protection du HTML existant
    html_blocks = []

    def save_html(match):

        html_blocks.append(match.group(0))
        return f"@@HTML{len(html_blocks)-1}@@"



    text = re.sub(
        r'<[^>]+>',
        save_html,
        text
    )


    # Echappement du texte normal

    text = (
        text.replace("&", "&amp;")
            .replace("<", "&lt;")
            .replace(">", "&gt;")
    )


    # Markdown inline

    text = re.sub(
        r'`([^`]+)`',
        r'<code>\1</code>',
        text
    )


    text = re.sub(
        r'\*\*(.*?)\*\*',
        r'<strong>\1</strong>',
        text
    )


    text = re.sub(
        r'\[([^\]]+)\]\(([^)]+)\)',
        r'<a href="\2">\1</a>',
        text
    )


    # Restauration HTML

    for i, block in enumerate(html_blocks):

        text = text.replace(
            f"@@HTML{i}@@",
            block
        )


    return text





def convert_md(text):

    lines = text.replace("\r\n","\n").split("\n")

    html=[]

    paragraph=[]

    in_code=False
    code=[]

    in_list=False

    in_table=False
    table_lines=[]



    def flush_paragraph():

        nonlocal paragraph

        if paragraph:

            html.append(
                "<p>" +
                inline(" ".join(paragraph)) +
                "</p>"
            )

            paragraph=[]




    def flush_table():

        nonlocal table_lines, in_table


        if not table_lines:
            return


        rows=[]


        for line in table_lines:

            cells=[
                c.strip()
                for c in line.strip().split("|")[1:-1]
            ]

            rows.append(cells)



        if len(rows)>=2 and all(
            re.match(r"^:?-+:?$", c)
            for c in rows[1]
        ):


            html.append("<table>")


            html.append("<thead><tr>")

            for c in rows[0]:

                html.append(
                    "<th>" +
                    inline(c) +
                    "</th>"
                )

            html.append("</tr></thead>")


            html.append("<tbody>")


            for row in rows[2:]:

                html.append("<tr>")

                for c in row:

                    html.append(
                        "<td>" +
                        inline(c) +
                        "</td>"
                    )

                html.append("</tr>")


            html.append("</tbody>")
            html.append("</table>")


        else:

            for row in rows:

                html.append(
                    "<p>" +
                    inline(" | ".join(row)) +
                    "</p>"
                )


        table_lines=[]
        in_table=False





    for line in lines:



        # Bloc code

        if line.startswith("```"):


            flush_paragraph()
            flush_table()


            if in_code:

                html.append(
                    "<pre><code>" +
                    "\n".join(code) +
                    "</code></pre>"
                )

                code=[]
                in_code=False


            else:

                in_code=True


            continue




        if in_code:

            code.append(
                line.replace("&","&amp;")
                    .replace("<","&lt;")
                    .replace(">","&gt;")
            )

            continue





        # Tableau

        if line.strip().startswith("|"):

            flush_paragraph()

            in_table=True
            table_lines.append(line)

            continue


        if in_table:

            flush_table()





        # HTML brut

        if line.strip().startswith("<"):

            flush_paragraph()

            html.append(line)

            continue





        # Ligne vide

        if not line.strip():

            flush_paragraph()


            if in_list:

                html.append("</ul>")
                in_list=False


            continue





        # Séparateur

        if line.strip()=="---":

            flush_paragraph()

            html.append("<hr>")

            continue





        # Titres

        m=re.match(
            r"^(#{1,6})\s+(.*)",
            line
        )


        if m:

            flush_paragraph()


            level=len(m.group(1))
            title=m.group(2)


            html.append(
                f'<h{level} id="{slugify(title)}">'
                +
                inline(title)
                +
                f'</h{level}>'
            )

            continue





        # Listes

        m=re.match(
            r"^\s*[-*]\s+(.*)",
            line
        )


        if m:

            flush_paragraph()


            if not in_list:

                html.append("<ul>")
                in_list=True


            html.append(
                "<li>" +
                inline(m.group(1)) +
                "</li>"
            )


            continue





        # Texte normal

        paragraph.append(
            line.strip()
        )




    flush_paragraph()


    if in_table:
        flush_table()


    if in_list:
        html.append("</ul>")



    return "\n".join(html)







# Génération HTML

for md_name, html_name in FILES:


    md_path = BASE / md_name
    html_path = BASE / html_name


    if not md_path.exists():

        print("Absent :", md_name)
        continue



    content = md_path.read_text(
        encoding="utf-8"
    )


    body = convert_md(content)



    page = f"""<!DOCTYPE html>
<html lang="fr">

<head>

<meta charset="utf-8">

<meta name="viewport" content="width=device-width, initial-scale=1">

<title>{md_name[:-3]}</title>

<style>

{css}

</style>

</head>


<body>

{body}

</body>

</html>
"""



    html_path.write_text(
        page,
        encoding="utf-8"
    )


    print("Créé :", html_name)